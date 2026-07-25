#!/usr/bin/env python3
"""ape.py — all build machinery for the Ape Escape decomp, in one file.

build.sh drives the per-build subcommands; the rest are on-demand helpers:

  extract-disc <image.bin> <outdir>   pull the boot EXE out of the disc image
  fix-delay-slots                     stdin->stdout asm filter (ASPSX delay-slot fill)
  gen-link <unit.mas.s ...>           generate split asm + linker script + map
  gen-undefined                       stdin(nm)->stdout linker defs for external syms
  report-diff <built> <orig> <map>    hash verdict + per-function diff report
  extract-func-asm [names|--all]      regenerate per-function asm from 800.s
  decompme <names...> [--offline]     create decomp.me scratches and print the
                                      links (falls back to paste-ready payload
                                      files in build/decompme/ when Cloudflare
                                      blocks non-browser clients); env
                                      DECOMPME_HOST / DECOMPME_WEB_HOST target
                                      another instance, e.g. the local one in
                                      ~/ape-tools/decomp.me (run-local.sh)
  mizuchi-prep [--as AS]              regenerate Mizuchi inputs (asm, objects, map)
  mizuchi-batch [N] [--rounds R]      decompile the N easiest matchable functions
                                      (by Mizuchi's difficulty score) and land
                                      verified matches on main (skips the
                                      Psy-Q lib region + split-camp codegen);
                                      --jobs concurrent pipelines, --models
                                      escalation tiers (cheap model first, Fable
                                      only for what it misses); usage-limit
                                      outages sleep until the reset and their
                                      picks stay eligible
  mizuchi-status                      is a batch running, round progress, totals
  mizuchi-merge                       land any leftover mizuchi/* match branches
  psyq-match                          byte-match Psy-Q SDK 4.5 .LIB objects
                                      against the lib region; writes function
                                      names to tools/psyq_names.json (grid
                                      tooltips show them)
  progress                            regenerate the README's progress section:
                                      progress.svg (summary bar + legend) and the
                                      interactive per-function grid (hover for
                                      name, matched cells link to their src/ file)
  build-disc                          playable disc image with the built EXE injected

Compatible with Python 3.9 (system python on macOS).
"""
import argparse
import concurrent.futures
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

# ---- image geometry ---------------------------------------------------------
VRAM_BASE = 0x80010000
FILE_BASE = 0x800            # 800.s starts at this file offset in the EXE
IMAGE_END = 0x800B5000       # VRAM end of the loaded image

# ---- CD-ROM geometry (raw MODE2/2352) ---------------------------------------
SECTOR_RAW = 2352
DATA_OFFSET = 24             # sync(12) + header(4) + subheader(8)
DATA_SIZE = 2048


# ==============================================================================
# ISO9660 disc reading
# ==============================================================================

class Disc:
    def __init__(self, path):
        self.f = open(path, "rb")

    def sector(self, lba):
        self.f.seek(lba * SECTOR_RAW + DATA_OFFSET)
        return self.f.read(DATA_SIZE)

    def read_extent(self, lba, size):
        out = bytearray()
        while size > 0:
            chunk = self.sector(lba)[: min(size, DATA_SIZE)]
            out += chunk
            size -= len(chunk)
            lba += 1
        return bytes(out)


def iso_dir(disc, lba, size):
    """Yield (name, lba, size, is_dir) for each record in a directory extent."""
    data = disc.read_extent(lba, size)
    pos = 0
    while pos < len(data):
        rec_len = data[pos]
        if rec_len == 0:  # records never span sector boundaries; skip padding
            pos = (pos // DATA_SIZE + 1) * DATA_SIZE
            continue
        rec = data[pos : pos + rec_len]
        ext_lba = struct.unpack_from("<I", rec, 2)[0]
        ext_size = struct.unpack_from("<I", rec, 10)[0]
        flags = rec[25]
        name_len = rec[32]
        name = rec[33 : 33 + name_len].decode("ascii", "replace")
        yield name, ext_lba, ext_size, bool(flags & 2)
        pos += rec_len


def locate_boot_exe(disc):
    """Return (boot_name, lba, size) of the executable SYSTEM.CNF points at."""
    pvd = disc.sector(16)
    assert pvd[0] == 1 and pvd[1:6] == b"CD001", "primary volume descriptor not found"
    root_lba = struct.unpack_from("<I", pvd, 156 + 2)[0]
    root_size = struct.unpack_from("<I", pvd, 156 + 10)[0]
    entries = {n.split(";")[0]: (l, s) for n, l, s, d in iso_dir(disc, root_lba, root_size) if not d}
    cnf = disc.read_extent(*entries["SYSTEM.CNF"]).decode("ascii", "replace")
    boot = re.search(r"BOOT\s*=\s*cdrom:\\?([^;\s]+)", cnf).group(1).split(";")[0]
    return (boot,) + entries[boot]


def cmd_extract_disc(args):
    outdir = Path(args.outdir)
    outdir.mkdir(parents=True, exist_ok=True)
    disc = Disc(args.image)
    boot, lba, size = locate_boot_exe(disc)
    print(f"SYSTEM.CNF BOOT -> {boot}")
    exe = disc.read_extent(lba, size)
    assert exe[:8] == b"PS-X EXE", "extracted file is not a PS-EXE"
    out = outdir / boot
    out.write_bytes(exe)
    print(f"wrote {out} ({len(exe)} bytes, 0x{len(exe):X})")
    print(f"sha1: {hashlib.sha1(exe).hexdigest()}")
    (outdir / (boot + ".sha1")).write_text(hashlib.sha1(exe).hexdigest() + "\n")


# ==============================================================================
# fix-delay-slots: ASPSX jump delay-slot filling that maspsx does not perform
# ==============================================================================
# The original PSY-Q assembler (ASPSX) expanded `la`/load/store macros and moved
# the second half into the delay slot of a following jump. maspsx instead forces
# noreorder and pads the jump with a nop, producing 4 words where the original
# build has 3. Only the exact, provably-safe pattern is rewritten (the nop must
# be one maspsx inserted itself, marked with its DEBUG comment).

# bare-symbol operand (optionally SYM+off), i.e. an assembler macro -- never a
# register, never a plain number, never something with a (base) register
_SYM = r"([A-Za-z_.][\w.$]*(?:\+\d+)?)"
RE_DS_LA = re.compile(rf"^\s*la\s+(\$\w+),\s*{_SYM}\s*$")
RE_DS_STORE = re.compile(rf"^\s*(sw|sh|sb)\s+(\$\w+),\s*{_SYM}\s*$")
RE_DS_LOAD = re.compile(rf"^\s*(lw|lh|lhu|lb|lbu)\s+(\$\w+),\s*{_SYM}\s*$")
RE_DS_J = re.compile(r"^\s*j\s+\$31\s*$")
RE_DS_NOP = re.compile(r"^\s*nop\s*#\s*DEBUG: branch/jump\s*$")


def cmd_fix_delay_slots(_args):
    lines = sys.stdin.read().splitlines()
    out = []
    i = 0
    while i < len(lines):
        if i + 2 < len(lines) and RE_DS_J.match(lines[i + 1]) and RE_DS_NOP.match(lines[i + 2]):
            m = RE_DS_LA.match(lines[i])
            if m:
                reg, sym = m.groups()
                out += [
                    f"lui\t{reg},%hi({sym})  # maspsx-fix: la split",
                    "j\t$31",
                    f"addiu\t{reg},{reg},%lo({sym})  # maspsx-fix: delay slot",
                ]
                i += 3
                continue
            m = RE_DS_STORE.match(lines[i])
            if m:
                op, reg, sym = m.groups()
                out += [
                    ".set\tnoat",
                    f"lui\t$at,%hi({sym})  # maspsx-fix: store split",
                    "j\t$31",
                    f"{op}\t{reg},%lo({sym})($at)  # maspsx-fix: delay slot",
                    ".set\tat",
                ]
                i += 3
                continue
            m = RE_DS_LOAD.match(lines[i])
            if m:
                op, reg, sym = m.groups()
                out += [
                    f"lui\t{reg},%hi({sym})  # maspsx-fix: load split",
                    "j\t$31",
                    f"{op}\t{reg},%lo({sym})({reg})  # maspsx-fix: delay slot",
                ]
                i += 3
                continue
        out.append(lines[i])
        i += 1
    sys.stdout.write("\n".join(out) + "\n")


# ==============================================================================
# 800.s parsing (shared by gen-link and extract-func-asm)
# ==============================================================================

RE_BYTES = re.compile(r"^\s*/\* ([0-9A-F]+) [0-9A-F]{8} ([0-9A-F]+) \*/")
RE_INSN = re.compile(r"^(\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/)\s+([a-z0-9.]+)")
RE_NOBYTES = re.compile(r"^\s*/\* ([0-9A-F]+) [0-9A-F]{8} \*/\s*\.(short|byte)\s+0[xX][0-9A-Fa-f]+")
RE_GLABEL = re.compile(r"^glabel (\S+)")
RE_ENDLABEL = re.compile(r"^endlabel (\S+)")
RE_NONMATCHING = re.compile(r"^nonmatching (\S+)")
RE_SECTION_TEXT = re.compile(r'^\.section \.text, "ax"')

# Doubleword (MIPS III) mnemonics: an R3000 cannot execute these, so any such
# line in the dump is data that spimdisasm disassembled as code. gas would
# either reject them or expand them as multi-word macros (sd -> sw/sw under a
# 32-bit ABI), so they are emitted as raw .word with the original bytes instead.
MIPS3_DATA_MNEMONICS = {
    "sd", "ld", "scd", "lld", "sdl", "sdr", "ldl", "ldr",
    "sdc1", "sdc2", "ldc1", "ldc2",
    "dmult", "dmultu", "ddiv", "ddivu",
    "dadd", "daddu", "daddi", "daddiu", "dsub", "dsubu",
    "dsll", "dsllv", "dsll32", "dsrl", "dsrlv", "dsrl32",
    "dsra", "dsrav", "dsra32", "dmfc0", "dmtc0", "dmfc1", "dmtc1", "dmfc2", "dmtc2",
}


def vram_of(offset):
    return VRAM_BASE + offset - FILE_BASE


def line_size(line):
    """Bytes emitted by one line of 800.s."""
    m = RE_BYTES.match(line)
    if m:
        return len(m.group(2)) // 2
    m = RE_NOBYTES.match(line)
    if m:
        return 2 if m.group(2) == "short" else 1
    return 0


def wordize_mips3(line):
    """Rewrite 64-bit-mnemonic lines to .word using the verified byte column."""
    m = RE_INSN.match(line)
    if m and m.group(3) in MIPS3_DATA_MNEMONICS:
        word = int.from_bytes(bytes.fromhex(m.group(2)), "little")
        return f"{m.group(1)} .word 0x{word:08X}  # data (was: {m.group(3)})"
    return line


def parse_800(path=None):
    """Return (lines, funcs, total) where funcs[name] = dict(start_line, end_line,
    start_off, end_off). start_line includes the function's `nonmatching` marker
    if present. Line indices are 0-based and end_line is inclusive."""
    path = path or ROOT / "asm" / "800.s"
    lines = path.read_text().splitlines()
    funcs = {}
    off = FILE_BASE
    cur = None            # (name, start_line, start_off)
    last_nonmatching = {}  # line idx -> name
    for i, line in enumerate(lines):
        m = RE_GLABEL.match(line)
        if m:
            if cur is not None:
                sys.exit(f"gen-link: glabel {m.group(1)} inside open function {cur[0]}")
            name = m.group(1)
            start_line = i
            j = i - 1
            while j >= 0 and lines[j].strip() == "":
                j -= 1
            if j >= 0 and last_nonmatching.get(j) == name:
                start_line = j
            cur = (name, start_line, off)
        m = RE_ENDLABEL.match(line)
        if m:
            if cur is None or cur[0] != m.group(1):
                sys.exit(f"gen-link: endlabel {m.group(1)} does not close {cur}")
            funcs[cur[0]] = {
                "start_line": cur[1], "end_line": i,
                "start_off": cur[2], "end_off": off,
            }
            cur = None
        m = RE_NONMATCHING.match(line)
        if m:
            last_nonmatching[i] = m.group(1)
        off += line_size(line)
    return lines, funcs, off - FILE_BASE


def addr_of(name):
    m = re.fullmatch(r"func_([0-9A-Fa-f]{8})", name)
    if not m:
        sys.exit(f"gen-link: cannot derive a VRAM address from name '{name}' "
                 "(renamed functions need a symbol map -- not implemented yet)")
    return int(m.group(1), 16)


# ==============================================================================
# gen-link: split asm + per-function C sections + linker script + map
# ==============================================================================

def split_c_unit(path, out_path):
    """Rewrite C-compiler asm so each function lives in .text.<name>."""
    lines = path.read_text().splitlines()
    ent_names = set(re.findall(r"^\s*\.ent\s+(\S+)", path.read_text(), re.M))
    forbidden = re.compile(r"^\s*\.(rdata|data|sdata|sbss|comm|lcomm)\b")
    out = []
    sectioned = set()
    for line in lines:
        if forbidden.match(line):
            sys.exit(
                f"gen-link: {path.name} emits data ({line.strip()}). Functions that "
                "produce rodata/data (e.g. switch jump tables, string literals) are "
                "not supported by the link generator yet."
            )
        # cc1 emits stray bare `.text` directives between .globl and .ent, so the
        # section switch must go directly before .ent (nothing follows it but code)
        m = re.match(r"^\s*\.ent\s+(\S+)", line)
        if m and m.group(1) not in sectioned:
            out.append(f'\t.section .text.{m.group(1)}, "ax"')
            sectioned.add(m.group(1))
        out.append(line)
    assert sectioned == ent_names, f"missed functions: {ent_names - sectioned}"
    out_path.write_text("\n".join(out) + "\n")


def cmd_gen_link(args):
    gen_dir = ROOT / "build" / "gen"
    gen_dir.mkdir(parents=True, exist_ok=True)

    lines, funcs, total = parse_800()
    span_list = sorted(funcs.items(), key=lambda kv: kv[1]["start_off"])

    def containing_span(off):
        for sname, f in span_list:  # ~1900 entries; linear scan is fine
            if f["start_off"] <= off < f["end_off"]:
                return sname
        return None

    units = {}
    for a in args.units:
        p = Path(a)
        names = re.findall(r"^\s*\.ent\s+(\S+)", p.read_text(), re.M)
        if not names:
            sys.exit(f"gen-link: no functions found in {p}")
        units[p] = names

    matched = {}  # func name -> unit basename
    for p, names in units.items():
        base = p.name.replace(".mas.s", "")
        for n in names:
            if n in matched:
                sys.exit(f"gen-link: {n} defined in both {matched[n]} and {base}")
            matched[n] = base

    # Map every matched C function to the asm glabel span containing it. spimdisasm
    # sometimes merges several tiny functions under one glabel; C may replace such a
    # span only as a complete group.
    span_group = {}  # span name -> [C func names sorted by addr]
    for n in matched:
        addr = addr_of(n)
        if addr % 4:
            sys.exit(f"gen-link: {n} address is not word-aligned")
        owner = containing_span(addr - VRAM_BASE + FILE_BASE)
        if owner is None:
            sys.exit(f"gen-link: {n} is defined in C but not found in asm/800.s")
        span_group.setdefault(owner, []).append(n)
    for owner, group in span_group.items():
        group.sort(key=addr_of)
        f = funcs[owner]
        if addr_of(group[0]) != vram_of(f["start_off"]):
            sys.exit(
                f"gen-link: C defines {group} inside asm function {owner} but not its "
                f"start 0x{vram_of(f['start_off']):08X}; the whole merged group must be decompiled together"
            )

    # ---- write 800_split.s: drop matched bodies, insert chunk sections ----
    spans = sorted((funcs[n]["start_line"], funcs[n]["end_line"], n) for n in span_group)
    span_by_start = {s[0]: s for s in spans}
    out = []
    pending_section = None
    i = 0
    while i < len(lines):
        if i in span_by_start:
            start, end, name = span_by_start[i]
            pending_section = vram_of(funcs[name]["end_off"])
            i = end + 1
            continue
        line = lines[i]
        if RE_SECTION_TEXT.match(line):
            line = f'.section .text.chunk_{VRAM_BASE:08X}, "ax"'
        elif pending_section is not None and line.strip() != "":
            out.append(f'.section .text.chunk_{pending_section:08X}, "ax"')
            pending_section = None
        out.append(wordize_mips3(line))
        i += 1
    (gen_dir / "800_split.s").write_text("\n".join(out) + "\n")

    # ---- write per-unit split asm ----
    for p in units:
        split_c_unit(p, gen_dir / (p.name.replace(".mas.s", "") + "_split.s"))

    # ---- build ordered item list: chunks + matched funcs ----
    items = []
    pos = VRAM_BASE
    for owner in sorted(span_group, key=lambda n: funcs[n]["start_off"]):
        f = funcs[owner]
        span_start, span_end = vram_of(f["start_off"]), vram_of(f["end_off"])
        if span_start > pos:
            items.append(("chunk", pos, span_start, None))
        group = span_group[owner]
        for j, n in enumerate(group):
            start = addr_of(n)
            end = addr_of(group[j + 1]) if j + 1 < len(group) else span_end
            items.append(("cfunc", start, end, n))
        pos = span_end
    end_vram = vram_of(FILE_BASE + total)
    if pos < end_vram:
        items.append(("chunk", pos, end_vram, None))

    # ---- linker script ----
    ld = [
        "OUTPUT_ARCH(mips)",
        "INCLUDE build/gen/undefined.ld",
        "SECTIONS",
        "{",
        f"    . = 0x{VRAM_BASE - FILE_BASE:08X};",
        "    .header : { build/obj/header.o(.data) }",
        f'    ASSERT(. == 0x{VRAM_BASE:08X}, "header must be exactly 0x800 bytes")',
    ]
    for kind, start, end, name in items:
        if kind == "chunk":
            sec, src = f".text.chunk_{start:08X}", "build/obj/800_split.o"
            label = f"chunk_{start:08X}"
        else:
            sec, src = f".text.{name}", f"build/obj/{matched[name]}.o"
            label = name
        ld.append(f"    .t_{start:08X} 0x{start:08X} : {{ {src}({sec}) }}")
        ld.append(f'    ASSERT(. == 0x{end:08X}, "SIZE MISMATCH in {label}: expected end 0x{end:08X}")')
    ld += [
        "    /DISCARD/ : { *(.text) *(.data) *(.rodata) *(.bss) *(.sbss) *(.scommon)",
        "                  *(.reginfo) *(.MIPS.abiflags) *(.mdebug*) *(.pdr) *(.comment)",
        "                  *(.gnu.attributes) *(.note*) *(.options) }",
        "}",
    ]
    (gen_dir / "link.ld").write_text("\n".join(ld) + "\n")

    # ---- map for diff reporting ----
    mapping = {"__header__": {"vram": VRAM_BASE - FILE_BASE, "offset": 0, "size": FILE_BASE, "source": "asm/header.s"}}
    for kind, start, end, name in items:
        key = name if name else f"chunk_{start:08X}"
        mapping[key] = {
            "vram": start,
            "offset": start - VRAM_BASE + FILE_BASE,
            "size": end - start,
            "source": f"src ({matched[name]}.c)" if name else "asm/800.s",
        }
    (gen_dir / "map.json").write_text(json.dumps(mapping, indent=1))

    print(f"gen-link: {len(matched)} C functions, {sum(1 for i in items if i[0] == 'chunk')} asm chunks, "
          f"image 0x{total:X} bytes")


# ==============================================================================
# gen-undefined: synthesize address-named symbols the image never defines
# ==============================================================================
# The dump references addresses outside the EXE (hardware registers, overlay
# RAM, junk jal targets inside data-as-code) plus a few unlabeled interior
# addresses. Their names encode their addresses, so defining each at its own
# address reproduces the original bytes exactly. Reads `nm` output for ALL
# objects (a symbol undefined in one object may be defined in another).

def cmd_gen_undefined(_args):
    undefined, defined = set(), set()
    for line in sys.stdin:
        parts = line.split()
        if len(parts) < 2:
            continue
        kind, name = parts[-2], parts[-1]
        (undefined if kind == "U" else defined).add(name)

    bad, defs, inside = [], {}, 0
    for name in undefined - defined:
        m = re.search(r"_([0-9A-Fa-f]{8})(?:_[A-Za-z]\w*)?$", name)
        if not m:
            bad.append(f"{name}: no address in name; cannot synthesize")
            continue
        addr = int(m.group(1), 16)
        if VRAM_BASE <= addr < IMAGE_END:
            inside += 1  # unlabeled interior address; name still encodes it correctly
        defs[name] = addr

    if bad:
        for b in sorted(set(bad)):
            print(f"gen-undefined: {b}", file=sys.stderr)
        sys.exit(1)

    print("/* auto-generated: address-named symbols with no definition in the dump */")
    for name in sorted(defs):
        print(f"{name} = 0x{defs[name]:08X};")
    print(f"gen-undefined: synthesized {len(defs)} symbols "
          f"({inside} unlabeled in-image addresses)", file=sys.stderr)


# ==============================================================================
# report-diff: final hash verdict with per-function diagnosis
# ==============================================================================

def cmd_report_diff(args):
    built = Path(args.built).read_bytes()
    orig = Path(args.orig).read_bytes()
    mapping = json.loads(Path(args.map).read_text())

    if built == orig:
        print(f"MATCH  {args.built} is byte-identical to {args.orig}")
        print(f"sha1: {hashlib.sha1(built).hexdigest()}")
        return

    print(f"MISMATCH  built {len(built)} bytes vs original {len(orig)} bytes")
    bad = 0
    for name, info in sorted(mapping.items(), key=lambda kv: kv[1]["offset"]):
        off, size = info["offset"], info["size"]
        b, o = built[off : off + size], orig[off : off + size]
        if b != o:
            bad += 1
            first = next(i for i, (x, y) in enumerate(zip(b, o)) if x != y) if min(len(b), len(o)) else 0
            print(f"  FAIL {name}  [{info['source']}]  offset 0x{off:X} size 0x{size:X}  "
                  f"first diff at +0x{first:X} (0x{off + first:X})")
            if bad >= 25:
                print("  ... (more failures suppressed)")
                break
    if bad == 0:
        print("  (no per-symbol diffs -- length mismatch or padding issue)")
    sys.exit(1)


# ==============================================================================
# extract-func-asm: standalone per-function asm from 800.s (context material)
# ==============================================================================

FUNC_HEADER = '.include "macro.inc"\n\n.set noat\n.set noreorder\n\n.section .text, "ax"\n\n'


def func_asm_text(lines, f):
    body = lines[f["start_line"] : f["end_line"] + 1]
    while body and not body[0].startswith("glabel"):  # drop nonmatching marker
        body.pop(0)
    return FUNC_HEADER + "\n".join(body) + "\n"


def cmd_extract_func_asm(args):
    lines, funcs, _ = parse_800()
    if args.names:
        missing = [n for n in args.names if n not in funcs]
        if missing:
            sys.exit(f"not found in 800.s: {missing}")
        names = args.names
    elif args.all:
        names = sorted(funcs)
    else:  # default: unmatched only
        names = sorted(n for n in funcs if not (ROOT / "src" / f"{n}.c").exists())

    outdir = Path(args.outdir)
    outdir.mkdir(parents=True, exist_ok=True)
    for n in names:
        (outdir / f"{n}.s").write_text(func_asm_text(lines, funcs[n]))
    print(f"wrote {len(names)} files to {outdir}")


# ==============================================================================
# decompme: create a decomp.me scratch per function and print its URL
# ==============================================================================
# decomp.me's gcc2.7.2-psx compiler is the same cpp -> cc1 -> maspsx -> GNU as
# chain build.sh uses, so -O2 -G8 -Wa,--aspsx-version=2.79 reproduces this
# project's codegen (minus the fix-delay-slots post-pass, which decomp.me's
# maspsx also lacks — a handful of address getter/setters will sit at ~99%
# there even with correct source). Scratches are created anonymously; the
# printed claim link makes whoever opens it first the owner.
#
# decomp.me sits behind Cloudflare, which sometimes challenges non-browser
# clients (HTTP 403, cf-mitigated: challenge). The POST cannot succeed then;
# the payload is written to build/decompme/ instead — <name>.json is the exact
# /api/scratch request body, and <name>.target.s / <name>.ctx.h are the same
# pieces for pasting into https://decomp.me/new by hand.

# DECOMPME_HOST switches the API target (e.g. a local instance on
# http://127.0.0.1:8000); DECOMPME_WEB_HOST is where the printed links point
# when the web UI lives elsewhere (the local frontend serves on :8080).
DECOMPME_HOST = os.environ.get("DECOMPME_HOST", "https://decomp.me")
DECOMPME_WEB_HOST = os.environ.get("DECOMPME_WEB_HOST", DECOMPME_HOST)
DECOMPME_COMPILER = "gcc2.7.2-psx"
DECOMPME_FLAGS = "-O2 -G8 -Wa,--aspsx-version=2.79"


def decompme_context():
    """mizuchi.yaml's getContextScript recipe, in-process: the GTE headers
    verbatim, then ctx.h with its preprocessor lines dropped."""
    inc = ROOT / "include"
    parts = [(inc / n).read_text() for n in ("inline_n.h", "gte_extra.h", "inline_x.h")]
    ctx = (inc / "ctx.h").read_text().splitlines()
    parts.append("\n".join(l for l in ctx if not l.startswith("#")) + "\n")
    return "".join(parts)


def decompme_payload(name, lines, funcs, context):
    # decomp.me assembles the asm against its own prelude; macro.inc isn't there
    asm = func_asm_text(lines, funcs[name])
    asm = "\n".join(l for l in asm.splitlines() if not l.startswith(".include"))
    payload = {
        "platform": "ps1",
        "compiler": DECOMPME_COMPILER,
        "compiler_flags": DECOMPME_FLAGS,
        "name": name,
        "diff_label": name,
        "target_asm": asm.strip("\n") + "\n",
        "context": context,
    }
    src = ROOT / "src" / f"{name}.c"
    if src.exists():  # share the current attempt; ctx.h arrives as `context`
        code = [l for l in src.read_text().splitlines() if l.strip() != '#include "ctx.h"']
        payload["source_code"] = "\n".join(code).strip("\n") + "\n"
    return payload
    # no source_code for open functions: decomp.me then seeds the scratch with
    # its own server-side m2c decompilation


def decompme_write_fallback(name, payload):
    outdir = ROOT / "build" / "decompme"
    outdir.mkdir(parents=True, exist_ok=True)
    (outdir / f"{name}.json").write_text(json.dumps(payload, indent=1))
    (outdir / f"{name}.target.s").write_text(payload["target_asm"])
    (outdir / f"{name}.ctx.h").write_text(payload["context"])
    print(f"  wrote build/decompme/{name}.json (POST body for {DECOMPME_HOST}/api/scratch)")
    print(f"        build/decompme/{name}.target.s + {name}.ctx.h (paste at {DECOMPME_HOST}/new;")
    print(f"        compiler {DECOMPME_COMPILER}, flags: {DECOMPME_FLAGS})")


def cmd_decompme(args):
    lines, funcs, _ = parse_800()
    missing = [n for n in args.names if n not in funcs]
    if missing:
        sys.exit(f"not found in 800.s: {missing}")
    context = decompme_context()
    for name in args.names:
        payload = decompme_payload(name, lines, funcs, context)
        if args.offline:
            print(f"{name}:")
            decompme_write_fallback(name, payload)
            continue
        req = urllib.request.Request(
            DECOMPME_HOST + "/api/scratch",
            data=json.dumps(payload).encode(),
            headers={
                "Content-Type": "application/json",
                "Accept": "application/json",
                "User-Agent": "ape-escape-decomp/ape.py decompme",
            },
        )
        try:
            with urllib.request.urlopen(req, timeout=120) as r:
                resp = json.load(r)
        except urllib.error.HTTPError as e:
            if e.code == 403 and "challenge" in (e.headers.get("cf-mitigated") or ""):
                print(f"{name}: decomp.me's Cloudflare is challenging non-browser clients")
                decompme_write_fallback(name, payload)
                continue
            sys.exit(f"{name}: decomp.me API error {e.code}: {e.read()[:500]!r}")
        except urllib.error.URLError as e:
            sys.exit(f"{name}: cannot reach decomp.me: {e.reason}")
        slug = resp["slug"]
        print(f"{name}: {DECOMPME_WEB_HOST}/scratch/{slug}")
        if resp.get("claim_token"):
            print(f"  claim (first visit owns it): "
                  f"{DECOMPME_WEB_HOST}/scratch/{slug}/claim?token={resp['claim_token']}")


# ==============================================================================
# mizuchi-prep: regenerate the inputs the Mizuchi pipeline consumes
# ==============================================================================
# Mizuchi (github.com/macabeus/mizuchi) drives Claude/m2c/decomp-permuter over
# the unmatched functions. Per function it needs: GAS asm to prompt with
# (asm/funcs/), a target object to objdiff against (build/funcs/), and a
# GNU-ld-style map tying every symbol to its object (build/mizuchi.map).
# All of it derives from 800.s + src/, so build.sh reruns this on every build;
# objects are only reassembled when their .s changed.

def cmd_mizuchi_prep(args):
    lines, funcs, _ = parse_800()
    # gen-link's map.json is the authoritative matched set: merged spimdisasm
    # spans put several functions in one src file, so filenames alone miss some
    map_json = ROOT / "build" / "gen" / "map.json"
    if not map_json.exists():
        sys.exit("mizuchi-prep: build/gen/map.json missing -- run build.sh first")
    mapping = json.loads(map_json.read_text())
    matched = {n for n, info in mapping.items() if info["source"].startswith("src")}
    unmatched = sorted(n for n in funcs if n not in matched)

    # per-function asm; drop files for functions that have since been matched
    asm_dir = ROOT / "asm" / "funcs"
    asm_dir.mkdir(parents=True, exist_ok=True)
    for n in unmatched:
        text = func_asm_text(lines, funcs[n])
        p = asm_dir / f"{n}.s"
        if not p.exists() or p.read_text() != text:
            p.write_text(text)
    live = {f"{n}.s" for n in unmatched}
    for stale in asm_dir.glob("*.s"):
        if stale.name not in live:
            stale.unlink()

    # target objects (same lax flags as 800_split: bodies may contain
    # data that disassembled as MIPS III mnemonics)
    ape_tools = os.environ.get("APE_TOOLS", str(Path.home() / "ape-tools"))
    as_bin = args.as_bin or f"{ape_tools}/binutils-mips/bin/mips-linux-gnu-as"
    obj_dir = ROOT / "build" / "funcs"
    obj_dir.mkdir(parents=True, exist_ok=True)

    def assemble(n):
        s, o = asm_dir / f"{n}.s", obj_dir / f"{n}.o"
        if o.exists() and o.stat().st_mtime >= s.stat().st_mtime:
            return 0
        subprocess.run([as_bin, "-EL", "-march=mips3", "-G0", "-W",
                        "-I", "include", "-o", str(o), str(s)],
                       check=True, cwd=ROOT)
        return 1

    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as ex:
        assembled = sum(ex.map(assemble, unmatched))
    for stale in obj_dir.glob("*.o"):
        if f"{stale.stem}.s" not in live:
            stale.unlink()

    # GNU-ld-style map (matched -> build/obj, unmatched -> build/funcs);
    # format must satisfy Mizuchi's .text-section + symbol-line parser
    out = ["# generated by ape.py mizuchi-prep -- GNU-ld-style symbol map for Mizuchi", ""]
    for n, f in sorted(funcs.items(), key=lambda kv: kv[1]["start_off"]):
        vram = vram_of(f["start_off"])
        size = f["end_off"] - f["start_off"]
        if n in matched:  # source is "src (<base>.c)"; merged spans share a base
            base = re.match(r"src \((.+)\.c\)", mapping[n]["source"]).group(1)
            obj = f"build/obj/{base}.o"
        else:
            obj = f"build/funcs/{n}.o"
        out.append(f" .text          0x{vram:016x}      0x{size:x} {obj}")
        out.append(f"                0x{vram:016x}                {n}")
    (ROOT / "build" / "mizuchi.map").write_text("\n".join(out) + "\n")

    print(f"mizuchi-prep: {len(unmatched)} unmatched ({assembled} objects reassembled), "
          f"{len(matched)} matched, map -> build/mizuchi.map")


# ==============================================================================
# mizuchi-batch / mizuchi-merge: hands-off decompilation rounds
# ==============================================================================
# One command drives the whole loop: pick the easiest open functions, build
# rich prompts through the Decomp Atlas API (embedding-matched examples), run
# the Mizuchi pipeline, land byte-identical-verified matches on main, and pop
# the run report in the browser. Repeat with --rounds and walk away.

ATLAS_URL = "http://localhost:3000"


def _mizuchi_env():
    """Environment for Mizuchi subprocesses: self-contained PATH, no nested
    Claude Code guard, production node. Returns (env, node_bin, cli_js)."""
    ape_tools = os.environ.get("APE_TOOLS", str(Path.home() / "ape-tools"))
    env = dict(os.environ)
    env["PATH"] = f"{ape_tools}/node/bin:{ape_tools}/pybin:{env.get('PATH', '')}"
    for var in ("CLAUDECODE", "CLAUDE_CODE_ENTRYPOINT", "CLAUDE_AGENT_SDK_VERSION"):
        env.pop(var, None)
    env["NODE_ENV"] = "production"
    mizuchi = Path(os.environ.get("MIZUCHI_DIR", f"{ape_tools}/mizuchi"))
    node = f"{ape_tools}/node/bin/node"
    cli = mizuchi / "dist" / "cli.js"
    for p in (node, cli):
        if not Path(p).exists():
            sys.exit(f"mizuchi-batch: missing {p} (install per README's Mizuchi section)")
    return env, mizuchi, node, str(cli)


def _http_json(path, payload):
    import urllib.error
    import urllib.request
    req = urllib.request.Request(ATLAS_URL + path, data=json.dumps(payload).encode(),
                                 headers={"Content-Type": "application/json"})
    try:
        with urllib.request.urlopen(req, timeout=300) as r:
            body = json.loads(r.read())
    except urllib.error.HTTPError as e:
        sys.exit(f"mizuchi-batch: atlas {path} failed ({e.code}): {e.read().decode()[:300]}")
    if isinstance(body, dict) and body.get("error"):
        sys.exit(f"mizuchi-batch: atlas {path} failed: {body['error']}")
    return body


def _atlas_up():
    import urllib.request
    try:
        urllib.request.urlopen(ATLAS_URL + "/", timeout=2)
        return True
    except Exception:
        return False


# Sony's prebuilt Psy-Q SDK libraries ("Library Programs (c) 1993-1997" string;
# the image's only syscall instructions). Known code — named by byte-matching
# the SDK's own .LIB objects (psyq-match, results in tools/psyq_names.json),
# never decompiled.
PSYQ_LIB_RANGE = range(0x80020BE8, 0x80031AA1)
PSYQ_NAMES = ROOT / "tools" / "psyq_names.json"


def _psyq_parse_lib(path):
    """Yield (module_name, lnk_bytes) from a Psy-Q LIB\\x01 archive: 20-byte
    module headers (name[8], date, u32 offset to LNK data, u32 offset to next
    module), both offsets relative to the header start."""
    data = path.read_bytes()
    if data[:4] != b"LIB\x01":
        raise ValueError(f"{path.name}: not a LIB\\x01 archive")
    p = 4
    while p + 20 <= len(data):
        name = data[p:p + 8].decode("ascii", "replace").strip()
        link_ofs, next_ofs = struct.unpack_from("<II", data, p + 12)
        yield name, data[p + link_ofs:p + next_ofs]
        p += next_ofs


def _psyq_skip_expr(d, p):
    """Skip a reloc expression tree (we only need the patch offsets)."""
    op = d[p]; p += 1
    if op == 0:                        # literal u32
        return p + 4
    if op in (2, 4, 12, 22):           # symbol / section base / start / end
        return p + 2
    if op in (36, 38, 44, 46, 48, 50): # binary ops: two sub-expressions
        p = _psyq_skip_expr(d, p)
        return _psyq_skip_expr(d, p)
    raise ValueError(f"unknown expr op {op}")


def _psyq_parse_obj(d):
    """Parse an LNK v2 object into ({section id: [name, bytes, relocs]},
    exports, locals) where exports/locals are [(name, section, offset)]."""
    if d[:4] != b"LNK\x02":
        raise ValueError("not LNK v2")
    p = 4
    sections, exports, locals_ = {}, [], []
    cur = None
    while p < len(d):
        tag = d[p]; p += 1
        if tag == 0:                   # end of object
            break
        elif tag == 2:                 # code bytes: u16 len + payload
            n = struct.unpack_from("<H", d, p)[0]; p += 2
            sections[cur][1] += d[p:p + n]; p += n
        elif tag == 6:                 # switch current section: u16 id
            cur = struct.unpack_from("<H", d, p)[0]; p += 2
        elif tag == 8:                 # zero fill: u32 count
            n = struct.unpack_from("<I", d, p)[0]; p += 4
            sections[cur][1] += bytes(n)
        elif tag == 10:                # reloc: u8 type, u16 offset, expr
            rtype = d[p]; p += 1
            off = struct.unpack_from("<H", d, p)[0]; p += 2
            p = _psyq_skip_expr(d, p)
            sections[cur][2].append((rtype, off))
        elif tag == 12:                # export: u16 sym, u16 sect, u32 off, str
            _, sect, off = struct.unpack_from("<HHI", d, p); p += 8
            n = d[p]; p += 1
            exports.append((d[p:p + n].decode("ascii", "replace"), sect, off))
            p += n
        elif tag == 14:                # import: u16 sym, str
            p += 2; n = d[p]; p += 1; p += n
        elif tag == 16:                # section: u16 id, u16 group, u8 align, str
            sid = struct.unpack_from("<H", d, p)[0]; p += 4
            p += 1
            n = d[p]; p += 1
            sections[sid] = [d[p:p + n].decode("ascii", "replace"), bytearray(), []]
            p += n
        elif tag == 18:                # local symbol: u16 sect, u32 off, str
            sect, off = struct.unpack_from("<HI", d, p); p += 6
            n = d[p]; p += 1
            locals_.append((d[p:p + n].decode("ascii", "replace"), sect, off))
            p += n
        elif tag == 28:                # source file name: u16 id, str
            p += 2; n = d[p]; p += 1; p += n
        elif tag == 46:                # processor type: u8
            p += 1
        elif tag == 48:                # bss symbol: u16 sym, u16 sect, u32 size, str
            p += 8; n = d[p]; p += 1; p += n
        else:
            raise ValueError(f"unknown tag {tag} at {p - 1}")
    return sections, exports, locals_


def _psyq_mask(nbytes, relocs):
    """0xFF where object bytes are link-invariant, zeroed where the linker
    patches: full words (type 16), j/jal targets (74, low 26 bits), and the
    16-bit halves of lui/addiu pairs (82/84) or gp-relative ops (100)."""
    mask = bytearray(b"\xff" * nbytes)
    for rtype, off in relocs:
        if off >= nbytes:
            continue
        if rtype == 16:
            mask[off:off + 4] = b"\x00" * 4
        elif rtype == 74:
            mask[off:off + 3] = b"\x00" * 3
            if off + 3 < nbytes:
                mask[off + 3] &= 0xFC
        elif rtype in (82, 84, 100):
            mask[off:off + 2] = b"\x00" * 2
        else:
            mask[off:off + 4] = b"\x00" * 4
    return bytes(mask)


def _psyq_modules(libdir):
    """[(lib, module, text bytes, reloc mask, [(offset, symbol), ...])] for
    every module with a .text section across all .LIB files in libdir."""
    mods = []
    for lib in sorted(libdir.glob("*.[Ll][Ii][Bb]")):
        try:
            modules = list(_psyq_parse_lib(lib))
        except ValueError as e:
            print(f"psyq-match: skipping {e}")
            continue
        for modname, lnk in modules:
            try:
                sections, exports, locals_ = _psyq_parse_obj(lnk)
            except ValueError as e:
                print(f"psyq-match: skipping {lib.name}:{modname} ({e})")
                continue
            for sid, (sname, sbytes, srelocs) in sections.items():
                if sname != ".text" or len(sbytes) < 8:
                    continue
                syms = sorted(
                    {(off, nm) for nm, sect, off in exports if sect == sid}
                    | {(off, nm) for nm, sect, off in locals_ if sect == sid})
                mods.append((lib.stem.upper(), modname, bytes(sbytes),
                             _psyq_mask(len(sbytes), srelocs), syms))
    return mods


def cmd_psyq_match(args):
    """Byte-match Psy-Q SDK library objects against the EXE's lib region and
    write the recovered names to tools/psyq_names.json. A module's .text lands
    contiguously in the EXE, so aligning any exported symbol with a function
    address pins the whole module — its anonymous static functions included
    (those get synthesized LIB_MODULE_offset names). Ape Escape's libs match
    Psy-Q SDK 4.5 (294/305 on 2026-07-26; the rest look SCEE-patched)."""
    libdir = Path(args.libs).expanduser()
    if not libdir.is_dir():
        sys.exit(f"psyq-match: {libdir} is not a directory (download Psy-Q "
                 "4.5's LIB dir — see README's Psy-Q section)")
    exe = (ROOT / "orig" / "SCES_015.64").read_bytes()
    t_addr = struct.unpack_from("<I", exe, 0x18)[0]

    def read(vaddr, n):
        off = 0x800 + (vaddr - t_addr)
        return exe[off:off + n] if 0 <= off <= len(exe) - n else b""

    _, funcs, _ = parse_800()
    targets = sorted(vram_of(f["start_off"]) for f in funcs.values()
                     if vram_of(f["start_off"]) in PSYQ_LIB_RANGE)
    mods = _psyq_modules(libdir)
    print(f"psyq-match: {len(mods)} SDK modules, {len(targets)} lib-region functions")

    names = {}
    placed = 0
    for lib, mod, body, mask, syms in mods:
        if not syms:
            continue
        hit = None
        for base in sorted({t - off for t in targets for off, _ in syms}):
            if base % 4:
                continue
            e = read(base, len(body))
            if len(e) == len(body) and all(
                    x & m == b & m for x, b, m in zip(e, body, mask)):
                hit = base
                break
        if hit is None:
            continue
        placed += 1
        for off, name in syms:
            names.setdefault(hit + off, (name, lib, mod, "module"))
        for t in targets:
            if hit <= t < hit + len(body) and t not in names:
                names[t] = (f"{lib}_{mod}_{t - hit:X}", lib, mod, "module-synth")

    named = [t for t in targets if t in names]
    real = [t for t in named if names[t][3] == "module"]
    out = {f"0x{t:08X}": {"name": names[t][0], "lib": names[t][1],
                          "module": names[t][2], "evidence": names[t][3]}
           for t in sorted(named)}
    PSYQ_NAMES.write_text(json.dumps(out, indent=1) + "\n")
    print(f"psyq-match: {placed} modules placed; {len(named)}/{len(targets)} "
          f"functions named ({len(real)} SDK symbols, "
          f"{len(named) - len(real)} synthesized statics)")
    print(f"psyq-match: wrote {PSYQ_NAMES.relative_to(ROOT)}")
    missing = [t for t in targets if t not in names]
    if missing:
        print("psyq-match: unmatched (likely SCEE-patched modules): "
              + ", ".join(f"0x{t:08X}" for t in missing))


_STORE_OPS = {"sb", "sh", "sw", "swl", "swr", "swc2"}
_NO_DEST_OPS = _STORE_OPS | {
    "beq", "bne", "blez", "bgtz", "bltz", "bgez", "bgezal", "bltzal",
    "j", "jal", "jr", "nop", "break", "syscall",
    "mtc0", "mtc2", "ctc2", "mult", "multu", "div", "divu",
}


def _needs_split_codegen(text):
    """True if the target asm carries split-camp codegen that provably cannot
    come out of the pinned toolchain — such functions need a 2.8.1-era second
    compiler config. Most fingerprints are a global addressed through a
    compiler-allocated register (split `lui %hi` + `%lo(reg)`): GCC 2.7.2 can
    only emit assembler macros for these, which expand via $at. Loads only
    count when base != dest (the assembler macro reuses the destination as
    base, so that shape comes out of both compilers). Two non-address
    fingerprints, epilogue scheduling and GNU-as div break traps, are
    explained inline."""
    # constant addresses render as %lo(sym) or, for raw addresses (scratchpad,
    # hardware regs), as (0xADDR & 0xFFFF) — same codegen rules apply to both
    lo = r"(?:%lo\([^)]*\)|\(0x[0-9A-Fa-f]+ & 0xFFFF\))"
    if re.search(rf"\bs(?:b|h|w|wl|wr|wc2)\s+\$\w+, {lo}\(\$(?!at\))", text):
        return True
    if any(m.group(1) != m.group(2) and m.group(2) != "at" for m in
           re.finditer(rf"\bl(?:bu?|hu?|w[lr]?)\s+\$(\w+), {lo}\(\$(\w+)\)", text)):
        return True
    # Epilogue scheduling: the split-camp compiler fills the jr delay slot
    # with the $sp restore even when that forces a load-hazard nop after
    # lw $ra; GCC 2.7.2 then restores $sp before the jr instead and leaves
    # the slot empty (matched func_80095000 fills the slot hazard-free and
    # is fine — the lw ra / nop / jr / addiu-sp shape is the split-only tell)
    if re.search(r"\blw\s+\$ra,[^\n]*\n\s*/\* \w+ \w+ \w+ \*/\s+nop\s*\n"
                 r"\s*/\* \w+ \w+ \w+ \*/\s+jr\s+\$ra\s*\n"
                 r"\s*/\* \w+ \w+ \w+ \*/\s+addiu\s+\$sp, \$sp, 0x", text):
        return True
    # Third form: a global's address materialised (lui + addiu %lo) into a
    # register then used only via constant nonzero offsets. GCC 2.7.2 folds
    # constant addresses into macro stores instead; its own `la` output only
    # appears when the address escapes into runtime arithmetic, which rewrites
    # or copies the base register before any offset access.
    lines = re.findall(r"^\s*/\* \w+ \w+ \w+ \*/\s+(\w+)\s*(.*)$", text, re.M)
    for i, (op, rest) in enumerate(lines):
        if op != "addiu":
            continue
        m = re.match(r"\$(\w+), \$(\w+), %lo\(", rest)
        if not m or m.group(1) != m.group(2) or m.group(1) == "at":
            continue
        base = m.group(1)
        offset_use = redefined = False
        const_regs = set()  # regs holding plain constants (ori/addiu from $zero, raw lui)
        derived = {base}    # base + regs computed from it (index arithmetic, copies)
        for op2, rest2 in lines[i + 1:]:
            # reads happen before the destination is written, so score the
            # offset access first — a load may deref AND redefine in one line
            if any(re.search(rf"0x[1-9a-fA-F][0-9a-fA-F]*\(\${r}\)", rest2) for r in derived):
                offset_use = True
            if op2 not in _NO_DEST_OPS and re.match(rf"\${base},", rest2):
                am = re.match(rf"\${base}, \${base}, \$(\w+)$", rest2)
                if op2 == "addu" and am and am.group(1) in const_regs:
                    pass  # constant-extended base (offset > 0x7FFF) — address still constant
                elif f"${base}" in rest2.split(", ")[1:]:
                    redefined = True  # self-arithmetic: a live pointer var (loops), 2.7.2's la
                    break
                else:
                    break  # unrelated overwrite just ends the base's lifetime
            elif op2 in ("ori", "addiu") and re.match(r"\$\w+, \$zero, ", rest2):
                const_regs.add(rest2.split(",")[0].lstrip("$"))
            elif op2 == "lui" and re.match(r"\$\w+, (?!%hi)", rest2):
                const_regs.add(rest2.split(",")[0].lstrip("$"))
            elif op2 in ("addu", "add", "move") and (dm := re.match(r"\$(\w+), (.*)$", rest2)) \
                    and any(f"${r}" in dm.group(2).split(", ") for r in derived):
                derived.add(dm.group(1))  # 2.7.2 uses the $at macro for indexed access;
                                          # allocated-reg base+index is split codegen
            elif op2 not in _NO_DEST_OPS and (wm := re.match(r"\$(\w+),", rest2)):
                const_regs.discard(wm.group(1))
                derived.discard(wm.group(1))
        if offset_use and not redefined:
            return True
    # GNU-as div break traps: the assembler's div/divu macro emits a
    # divide-by-zero check (bnez divisor / nop / break 7) and, for signed div,
    # an $at-based -1/0x8000 overflow check ending in break 6. maspsx
    # --aspsx-version=2.79 expands div trap-less; --expand-div (not passed by
    # build.sh) adds a register-reuse nop after the final mflo that the
    # originals lack, so the pinned pipeline can never emit this shape —
    # proven on func_800A0BEC (see its header comment). That function is
    # matched via handwritten asm reproducing the traps verbatim, which is
    # fine here: the picker and mizuchi-status scan unmatched dumps only, and
    # cmd_progress classifies src/-matched functions before fingerprinting.
    if re.search(r"\bdivu?\s+\$zero, [^\n]*\n"
                 r"\s*/\* \w+ \w+ \w+ \*/\s+bnez\s+[^\n]*\n"
                 r"\s*/\* \w+ \w+ \w+ \*/\s+nop\s*\n"
                 r"\s*/\* \w+ \w+ \w+ \*/\s+break\s+7\b", text):
        return True
    return False


def _difficulty_scores(node, mizuchi):
    """Mizuchi's 0-1 difficulty score per function (higher = harder): the
    logistic regression over instruction/branch/label counts that mizuchi-db
    trains on matched-vs-unmatched functions, surfaced by the decomp-atlas UI.
    Bridged via tools/difficulty_scores.mjs against mizuchi-db.json (rebuilt
    by index-codebase at the start of every batch round). Returns
    {name: score}, or None so the picker falls back to its size ordering."""
    db = ROOT / "mizuchi-db.json"
    if node is None or not db.exists():
        return None
    try:
        out = subprocess.run(
            [node, str(ROOT / "tools" / "difficulty_scores.mjs"), str(mizuchi), str(db)],
            capture_output=True, text=True, check=True, timeout=300)
        return json.loads(out.stdout)
    except (subprocess.SubprocessError, json.JSONDecodeError) as e:
        lines = (getattr(e, "stderr", "") or str(e)).strip().splitlines()
        msg = next((l for l in lines if "Error" in l), lines[0] if lines else str(e))
        print(f"mizuchi-batch: difficulty scores unavailable ({msg.strip()}); "
              "picking by size instead")
        return None


def _pick_functions(count, skip, scores=None):
    """Easiest-first among asm/funcs, minus known no-gos: padding nops,
    BIOS-call thunks, COP0 users, switch jump tables (the link generator
    cannot place compiler-emitted rodata yet), data or hand-written asm the
    disassembler flags as non-compiler output, data tables that decode as
    jumps to impossible addresses, Psy-Q library code, and split-camp codegen
    the pinned compiler cannot produce, and fallthrough fragments from bad
    function splits (no exit instruction — unmatchable in C). "Easiest" is
    Mizuchi's difficulty score when given (from _difficulty_scores; it weighs
    branch and label counts, not just size); ties and the no-scores fallback
    use the older pure-computation-first, fewest-instructions order."""
    picks = []
    for s in sorted((ROOT / "asm" / "funcs").glob("*.s")):
        if s.stem in skip:
            continue
        text = s.read_text()
        insn_lines = re.findall(r"^\s*/\* [0-9A-F].*", text, re.M)
        insns = len(insn_lines)
        if insns < 2 or "jtbl_" in text or "alabel D_" in text:
            continue  # alabel D_ inside a body = data disassembled as code
        if not re.search(r"\b(?:jr|j|b)\s", insn_lines[-2]):
            continue  # a real function's last two instructions are an exit
                      # (jr $ra, or an unconditional j/b loop or tail jump)
                      # plus its delay slot; anything else falls through the
                      # end — a fragment from a bad split (func_8007D590 =
                      # the first 7 insns of func_8007D5AC's prologue) that
                      # only an asm transcription could ever "match"
        if "handwritten instruction" in text:
            continue  # non-compiler opcodes: data-as-code (trig tables) or hand asm;
                      # either way GCC can never match it, and Claude "matches" these
                      # by dumping raw .word blobs in asm() (func_800ABFD0, 2026-07-13)
        targets = re.findall(r"\bj(?:al)?\s+func_([0-9A-Fa-f]{8})", text)
        if any(not 0x80000000 <= int(t, 16) < 0x80200000 for t in targets):
            continue  # jump targets outside PS1 RAM: a data table whose words all
                      # decode as valid j instructions, so no handwritten-instruction
                      # marker to catch it (func_800AA1E0's fake .reloc "match")
        if re.search(r"\bjr\s+\$t\d", text) or re.search(r"\b(mtc0|mfc0|rfe)\b", text):
            continue
        if int(s.stem[5:], 16) in PSYQ_LIB_RANGE or _needs_split_codegen(text):
            continue
        # constant-address access is where the two compiler camps differ, so
        # pure-computation functions are the safest bets — try them first
        risky = 1 if re.search(r"%hi\(|%lo\(| & 0xFFFF\)|\$gp\b", text) else 0
        picks.append((risky, insns, s.stem))
    picks.sort()
    if scores:
        # stable sort: equal scores keep the (risky, insns) order from above;
        # names the db somehow lacks score 2.0 and sink below every real 0-1
        picks.sort(key=lambda t: scores.get(t[2], 2.0))
    return [name for _, _, name in picks[:count]]


def _attempt_outcomes(names, results_paths):
    """Which of names died in the given run-results files: dead means every
    Claude attempt failed as a process error before emitting any code
    (usage-limit exits and the like), or the function never made it into a
    results file at all. Dead picks were never genuinely tried, so they must
    stay off the skip-list — on 2026-07-13 nine rate-limited rounds burned 163
    easiest-first picks that way. Also reports whether an explicit usage-limit
    error was seen."""
    dead, limit_hit, seen = set(), False, set()
    for path in results_paths:
        for res in json.loads(path.read_text()).get("results", []):
            n = res.get("functionName")
            if n not in names:
                continue
            seen.add(n)
            genuine = False
            for att in res.get("attempts", []):
                for p in att.get("pluginResults", []):
                    if p.get("pluginId") != "claude-runner":
                        continue
                    if p.get("status") == "success" or (p.get("data") or {}).get("generatedCode"):
                        genuine = True
                    elif "hit your limit" in json.dumps(p.get("sections", [])):
                        limit_hit = True
            if not genuine:
                dead.add(n)
    return dead | (set(names) - seen), limit_hit


def _limit_reset_seconds(results_paths):
    """Best-effort seconds until the usage limit resets, parsed from the error
    text in the given run-results files ('...limit reached|<epoch>' or
    '... resets 3pm'); 30 minutes when unrecognized, capped at 6 hours. A retry
    that lands early is nearly free: dead calls spend no usage and their picks
    stay off the skip-list."""
    import datetime
    epoch, clock = 0, None
    for path in results_paths:
        text = path.read_text()
        for m in re.finditer(r"limit reached\|(\d{10})", text):
            epoch = max(epoch, int(m.group(1)))
        for m in re.finditer(r"resets?\s+(?:at\s+)?(\d{1,2})(?::(\d{2}))?\s*([ap]m)", text, re.I):
            clock = m
    if epoch:
        return max(60, min(epoch - int(time.time()) + 120, 6 * 3600))
    if clock:
        h = int(clock.group(1)) % 12 + (12 if clock.group(3).lower() == "pm" else 0)
        now = datetime.datetime.now()
        target = now.replace(hour=h, minute=int(clock.group(2) or 0), second=0, microsecond=0)
        if target <= now:
            target += datetime.timedelta(days=1)
        return max(60, min(int((target - now).total_seconds()) + 120, 6 * 3600))
    return 1800


def _tier_specs(spec):
    """Parse --models: comma-separated model[:maxRetries]. Retries default to
    mizuchi.yaml's maxRetries when omitted."""
    tiers = []
    for part in filter(None, (s.strip() for s in spec.split(","))):
        model, _, retries = part.partition(":")
        tiers.append((model, int(retries) if retries else None))
    if not tiers:
        sys.exit("mizuchi-batch: --models needs at least one model")
    return tiers


def _job_config(jobname, model, retries):
    """Derive a per-job config from mizuchi.yaml: own outputDir + promptsDir so
    concurrent pipelines share nothing (claude-cache.json resolves into
    outputDir too), plus the tier's model/maxRetries. Written next to
    mizuchi.yaml because every relative path inside resolves from the config
    file's directory."""
    text = (ROOT / "mizuchi.yaml").read_text()
    subs = [(r"(?m)^(  outputDir:).*$", rf"\1 ./mizuchi-out/jobs/{jobname}"),
            (r"(?m)^(  promptsDir:).*$", rf"\1 ./mizuchi-out/jobs/{jobname}/prompts"),
            (r"(?m)^(    model:).*$", rf"\1 {model}")]
    if retries is not None:
        subs.append((r"(?m)^(  maxRetries:).*$", rf"\1 {retries}"))
    for pat, repl in subs:
        text, n = re.subn(pat, repl, text)
        if n != 1:
            sys.exit(f"mizuchi-batch: expected exactly one match for {pat!r} "
                     f"in mizuchi.yaml, found {n} — update _job_config")
    cfg = ROOT / f".mizuchi-{jobname}.yaml"
    cfg.write_text(text)
    return cfg


def _run_tier(names, model, retries, jobs, env, mizuchi, node, cli, tag):
    """One pass over names at a single model tier, sharded round-robin across
    up to `jobs` concurrent pipelines (picks are easiest-first, so round-robin
    balances the load). A single job inherits the terminal for Mizuchi's live
    UI; parallel jobs log to mizuchi-out/jobs/<job>/run.log. Returns every
    run-results JSON the pass wrote."""
    jobs = max(1, min(jobs, len(names)))
    launched = []
    for k in range(jobs):
        shard = names[k::jobs]
        jobname = f"{tag}-j{k}"
        jobdir = ROOT / "mizuchi-out" / "jobs" / jobname
        shutil.rmtree(jobdir, ignore_errors=True)
        (jobdir / "prompts").mkdir(parents=True)
        for n in shard:
            shutil.copytree(ROOT / "prompts" / n, jobdir / "prompts" / n)
        cmd = [node, cli, "run", "--config", str(_job_config(jobname, model, retries))]
        if jobs == 1:
            subprocess.run(cmd, cwd=mizuchi, env=env)
            launched.append((jobname, shard, jobdir, None, None))
        else:
            log = (jobdir / "run.log").open("w")
            proc = subprocess.Popen(cmd, cwd=mizuchi, env=env, stdout=log,
                                    stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL)
            launched.append((jobname, shard, jobdir, proc, log))
    results = []
    for jobname, shard, jobdir, proc, log in launched:
        if proc:
            rc = proc.wait()
            log.close()
            matched = [n for n in shard if _branch_ahead(f"mizuchi/{n}")]
            print(f"  {jobname}: exit {rc}, matched {len(matched)}/{len(shard)}"
                  + (f" ({', '.join(matched)})" if matched else "")
                  + f" — log: {jobdir.relative_to(ROOT)}/run.log")
        results += sorted(jobdir.glob("run-results-*.json"))
    return results


def _branch_ahead(branch):
    """True if the branch exists and has a commit main doesn't (a real match)."""
    r = subprocess.run(["git", "rev-list", "--count", f"main..{branch}"],
                       cwd=ROOT, capture_output=True, text=True)
    return r.returncode == 0 and int(r.stdout.strip() or 0) > 0


def _merge_match_branches(branches):
    """Cherry-pick each match commit onto main, clean up worktree + branch,
    then rebuild to verify the combined result is still byte-identical."""
    landed = []
    wt = subprocess.run(["git", "worktree", "list", "--porcelain"],
                        cwd=ROOT, capture_output=True, text=True).stdout
    wt_of = {}  # branch ref -> worktree path
    cur = None
    for line in wt.splitlines():
        if line.startswith("worktree "):
            cur = line.split(" ", 1)[1]
        elif line.startswith("branch ") and cur:
            wt_of[line.split(" ", 1)[1]] = cur

    for b in branches:
        if _branch_ahead(b):
            r = subprocess.run(["git", "cherry-pick", f"main..{b}"], cwd=ROOT,
                               capture_output=True, text=True)
            if r.returncode != 0:
                subprocess.run(["git", "cherry-pick", "--abort"], cwd=ROOT, capture_output=True)
                print(f"mizuchi-merge: SKIPPED {b} (cherry-pick failed):\n{r.stderr.strip()}")
                continue
            landed.append(b)
        path = wt_of.get(f"refs/heads/{b}")
        if path:
            subprocess.run(["git", "worktree", "remove", "--force", path],
                           cwd=ROOT, capture_output=True)
        subprocess.run(["git", "branch", "-D", b], cwd=ROOT, capture_output=True)
    subprocess.run(["git", "worktree", "prune"], cwd=ROOT, capture_output=True)

    if landed:
        print(f"mizuchi-merge: landed {len(landed)} match(es) on main; verifying build")
        subprocess.run(["bash", "build.sh"], cwd=ROOT, check=True)
        # the verify build refreshed the progress grid (svg + README block + cell
        # sprites); record it with the matches it reflects
        grid_paths = ["progress.svg", "README.md", ".github/progress"]
        if subprocess.run(["git", "status", "--porcelain", "--", *grid_paths],
                          cwd=ROOT, capture_output=True, text=True).stdout.strip():
            subprocess.run(["git", "add", *grid_paths], cwd=ROOT, check=True)
            subprocess.run(["git", "commit", "-m", "update progress grid"],
                           cwd=ROOT, check=True)
    return landed


def _open_latest_report():
    reports = sorted((ROOT / "mizuchi-out").rglob("run-report-*.html"),
                     key=lambda p: p.stat().st_mtime)
    if reports:
        subprocess.run(["open", str(reports[-1])], check=False)
        print(f"report: {reports[-1]}")


def cmd_mizuchi_batch(args):
    env, mizuchi, node, cli = _mizuchi_env()
    cfg = str(ROOT / "mizuchi.yaml")
    tiers = _tier_specs(args.models)
    skip_file = ROOT / "mizuchi-out" / "skip.json"
    skip = set()
    if skip_file.exists() and not args.retry_failed:
        skip = set(json.loads(skip_file.read_text()).get("failed", []))

    for rnd in range(1, args.rounds + 1):
        print(f"\n===== mizuchi-batch round {rnd}/{args.rounds} =====")

        # fresh baseline: byte-identical build + regenerated asm/funcs, objects, map
        subprocess.run(["bash", "build.sh"], cwd=ROOT, check=True)
        # refresh index (incremental) so prompts use up-to-date examples
        subprocess.run([node, cli, "index-codebase", "--config", cfg],
                       cwd=mizuchi, env=env, check=True)

        scores = _difficulty_scores(node, mizuchi) or {}
        names = args.names or _pick_functions(args.count, skip, scores)
        if not names:
            print("mizuchi-batch: no eligible functions left")
            return
        if scores:
            print(f"round {rnd}: {len(names)} function(s), "
                  "Mizuchi difficulty (0-1, lower = easier):")
            for n in names:
                sc = scores.get(n)
                print(f"  {n}  {sc:.3f}" if sc is not None else f"  {n}  -")
        else:
            print(f"round {rnd}: {len(names)} functions: {', '.join(names)}")

        # rich prompts via the Atlas API (spawn a server if none is running)
        spawned = None
        if not _atlas_up():
            spawned = subprocess.Popen([node, cli, "atlas", "--config", cfg],
                                       cwd=mizuchi, env=env,
                                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            for _ in range(60):
                if _atlas_up():
                    break
                time.sleep(1)
            else:
                sys.exit("mizuchi-batch: atlas server did not come up on :3000")
        try:
            _http_json("/api/loadProject", {})
            prompts = ROOT / "prompts"
            shutil.rmtree(prompts, ignore_errors=True)
            prompts.mkdir()
            for n in names:
                prompt = _http_json("/api/buildPrompt", {"functionId": n})["prompt"]
                asm = (ROOT / "asm" / "funcs" / f"{n}.s").read_text()
                _http_json("/api/savePrompt",
                           {"functionName": n, "promptContent": prompt, "asm": asm})
        finally:
            if spawned:
                spawned.terminate()

        # the pipeline itself (claude + m2c + permuter + objdiff + integrator),
        # sharded across --jobs concurrent runs; each --models tier only sees
        # what the previous ones missed, so the cheap first tier absorbs the
        # easy picks and the last (strongest) model is spent on stragglers only
        shutil.rmtree(ROOT / "mizuchi-out" / "jobs", ignore_errors=True)
        final_attempted, abort = set(), None
        for ti, (model, retries) in enumerate(tiers):
            survivors = [n for n in names if not _branch_ahead(f"mizuchi/{n}")]
            while survivors and not abort:
                print(f"round {rnd}: tier {ti + 1}/{len(tiers)} ({model}): "
                      f"{len(survivors)} function(s)")
                res = _run_tier(survivors, model, retries, args.jobs,
                                env, mizuchi, node, cli, f"t{ti}")
                dead, limit_hit = _attempt_outcomes(set(survivors), res)
                if ti == len(tiers) - 1:
                    final_attempted |= set(survivors) - dead
                if not dead:
                    break
                print(f"round {rnd}: {len(dead)} function(s) never reached Claude"
                      + (" - usage limit hit" if limit_hit else "")
                      + f"; kept off the skip-list: {', '.join(sorted(dead))}")
                if not limit_hit:
                    # process failures without a limit error: don't loop blind
                    if len(dead) == len(survivors):
                        abort = ("every Claude call in the pass died - fix the "
                                 "CLI before burning more picks")
                    break
                if args.no_wait_limit:
                    abort = "usage limit hit; re-run after it resets (its picks stayed eligible)"
                    break
                secs = _limit_reset_seconds(res)
                until = time.strftime("%H:%M", time.localtime(time.time() + secs))
                print(f"round {rnd}: usage limit hit; sleeping until ~{until}, "
                      f"then retrying {len(dead)} function(s)")
                time.sleep(secs)
                survivors = sorted(dead)
            if abort:
                break

        matched = [n for n in names if _branch_ahead(f"mizuchi/{n}")]
        # only functions the strongest tier genuinely attempted and missed go
        # on the skip-list; anything cut short (limit, process death) stays
        # eligible for the next batch
        failed = sorted(final_attempted - set(matched))
        skip |= set(failed)
        skip_file.parent.mkdir(exist_ok=True)
        skip_file.write_text(json.dumps({"failed": sorted(skip)}, indent=1))

        if matched and not args.no_merge:
            _merge_match_branches([f"mizuchi/{n}" for n in matched])
        _open_latest_report()
        print(f"round {rnd}: matched {len(matched)}/{len(names)}"
              + (f" ({', '.join(matched)})" if matched else "")
              + (f", failed: {', '.join(failed)}" if failed else ""))
        if abort:
            sys.exit(f"mizuchi-batch: {abort}")


def cmd_mizuchi_status(_args):
    """One-shot snapshot of the decompilation loop: is a batch running, how far
    along is the current round, and where things stand overall."""
    def pids_of(pattern):
        r = subprocess.run(["pgrep", "-f", pattern], capture_output=True, text=True)
        return r.stdout.split()

    batch = pids_of("ape.py mizuchi-batch")
    pipeline = pids_of("dist/cli.js run")
    if batch or pipeline:
        print(f"batch: RUNNING (pid {', '.join(batch + pipeline)})")
    else:
        print("batch: not running")

    prompts = sorted(p.name for p in (ROOT / "prompts").glob("*") if p.is_dir()) \
        if (ROOT / "prompts").exists() else []
    if prompts:
        states = []
        for n in prompts:
            if (ROOT / "src" / f"{n}.c").exists():
                state = "landed"
            elif _branch_ahead(f"mizuchi/{n}"):
                state = "matched"
            else:
                state = "open" if not (batch or pipeline) else "pending"
            states.append(f"{n} [{state}]")
        print(f"round: {len(prompts)} functions: " + ", ".join(states))

    map_json = ROOT / "build" / "gen" / "map.json"
    if map_json.exists():
        mapping = json.loads(map_json.read_text())
        matched = sum(1 for v in mapping.values() if v["source"].startswith("src"))
        libbed = handwritten = split = open_fns = 0
        for s in (ROOT / "asm" / "funcs").glob("*.s"):
            open_fns += 1
            text = s.read_text()
            if int(s.stem[5:], 16) in PSYQ_LIB_RANGE:
                libbed += 1
            elif "handwritten instruction" in text:
                handwritten += 1
            elif _needs_split_codegen(text):
                split += 1
        print(f"total: {matched} matched, {open_fns} open"
              f" ({libbed} Psy-Q lib, {handwritten} data/hand-asm,"
              f" {split} await 2.8.1-era compiler)")

    skip_file = ROOT / "mizuchi-out" / "skip.json"
    if skip_file.exists():
        failed = json.loads(skip_file.read_text()).get("failed", [])
        if failed:
            print(f"skip-list: {len(failed)} functions (--retry-failed to reconsider)")

    branches = subprocess.run(["git", "branch", "--list", "mizuchi/*", "--format=%(refname:short)"],
                              cwd=ROOT, capture_output=True, text=True).stdout.split()
    unmerged = [b for b in branches if _branch_ahead(b)]
    if unmerged:
        print(f"unmerged matches: {', '.join(unmerged)} (land with: ape.py mizuchi-merge)")

    reports = sorted((ROOT / "mizuchi-out").rglob("run-report-*.html"),
                     key=lambda p: p.stat().st_mtime)
    if reports:
        import datetime
        ts = datetime.datetime.fromtimestamp(reports[-1].stat().st_mtime).strftime("%H:%M")
        print(f"last report ({ts}): {reports[-1].relative_to(ROOT)}")


def cmd_mizuchi_merge(_args):
    branches = subprocess.run(["git", "branch", "--list", "mizuchi/*", "--format=%(refname:short)"],
                              cwd=ROOT, capture_output=True, text=True).stdout.split()
    if not branches:
        print("mizuchi-merge: no mizuchi/* branches")
        return
    landed = _merge_match_branches(branches)
    print(f"mizuchi-merge: {len(landed)} landed, {len(branches) - len(landed)} cleaned up")


# ==============================================================================
# progress: regenerate progress.svg + the README's interactive function grid
# ==============================================================================
# One cell per 800.s function in address order: green = matched (C in src/),
# outlined = open and matchable under the pinned compiler, gray = awaits the
# 2.8.1-era second compiler, blue = Psy-Q library code (to be signature-named).
# progress.svg carries the summary line + bar + legend; the grid itself is
# inline HTML in README.md between the progress-grid markers, one <img> per
# function, so GitHub's renderer gives every cell a hover tooltip (name ·
# status) and matched cells link to their src/ file (the other classes have no
# per-function file on GitHub — asm/funcs/ is generated, not committed). The
# <sub> wrapper is what keeps the grid dense: GitHub's stylesheet gives sub
# line-height:0, so row pitch is the 14px cell image height instead of the
# README's 24px text line-height. GitHub's sanitizer keeps exactly this markup
# (a/img/sub/br, title attrs, relative hrefs) — verified via the /markdown API.
# build.sh runs this after every verified build, but only in the main checkout:
# Mizuchi worktrees commit with `git add -A`, and per-branch grid deltas would
# collide when the match branches are cherry-picked onto main.

GRID_BEGIN = "<!-- progress-grid:begin -- generated by `ape.py progress`, do not edit -->"
GRID_END = "<!-- progress-grid:end -->"
CELL_DIR = ".github/progress"          # 14x14 cell sprites the grid <img>s point at
CELL_RECTS = {
    "m": '<rect x="1" y="1" width="12" height="12" rx="2" fill="#3fb950"/>',
    "o": '<rect x="1.5" y="1.5" width="11" height="11" rx="2" fill="none" stroke="#80808066"/>',
    "s": '<rect x="1" y="1" width="12" height="12" rx="2" fill="#80808038"/>',
    "p": '<rect x="1" y="1" width="12" height="12" rx="2" fill="#58a6ff59"/>',
}
STATUS_LABEL = {"m": "matched", "o": "open",
                "s": "awaits 2.8.1-era compiler", "p": "Psy-Q library"}


def cmd_progress(args):
    lines, funcs, _ = parse_800()
    order = sorted(funcs.items(), key=lambda kv: kv[1]["start_off"])
    psyq_names = json.loads(PSYQ_NAMES.read_text()) if PSYQ_NAMES.exists() else {}

    counts = {"m": 0, "o": 0, "s": 0, "p": 0}
    cells = []
    for n, f in order:
        if (ROOT / "src" / f"{n}.c").exists():
            c = "m"
        elif vram_of(f["start_off"]) in PSYQ_LIB_RANGE:
            c = "p"
        elif _needs_split_codegen(func_asm_text(lines, f)):
            c = "s"
        else:
            c = "o"
        counts[c] += 1
        cells.append((n, c))

    total = len(cells)
    reach = counts["m"] + counts["o"]      # what the pinned compiler can address
    cols, pitch = 55, 14                   # 12px cells on a 14px pitch, as HTML <img>s
    width = cols * pitch                   # svg width == grid width so the edges line up
    bar_y, leg_y = 24, 42
    height = leg_y + 14

    svg = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
        f'viewBox="0 0 {width} {height}" role="img" aria-label="decompilation progress">',
        "<style>",
        ".f rect{width:10px;height:10px;rx:2}",
        ".m{fill:#3fb950}",
        ".o{fill:none;stroke:#80808066}",
        ".s{fill:#80808038}",
        ".p{fill:#58a6ff59}",
        "text{font:600 13px -apple-system,BlinkMacSystemFont,'Segoe UI',Helvetica,Arial,sans-serif;fill:#8b949e}",
        ".sub{font-weight:400;font-size:12px}",
        "</style>",
        f'<text x="0" y="15">{counts["m"]:,} / {total:,} functions matched · {counts["m"] / total:.1%}</text>',
        f'<text x="{width}" y="15" text-anchor="end" class="sub">'
        f'{counts["m"] / reach:.1%} of the GCC 2.7.2-matchable set</text>',
        f'<clipPath id="r"><rect x="0" y="{bar_y}" width="{width}" height="8" rx="4"/></clipPath>',
        f'<g clip-path="url(#r)"><rect x="0" y="{bar_y}" width="{width}" height="8" fill="#80808026"/>',
    ]
    x = 0.0
    for c, color in (("m", "#3fb950"), ("o", None), ("s", "#80808045"), ("p", "#58a6ff70")):
        w = width * counts[c] / total
        if color:
            svg.append(f'<rect x="{x:.1f}" y="{bar_y}" width="{w:.1f}" height="8" fill="{color}"/>')
        x += w
    svg.append("</g>")

    named_p = sum(1 for n, c in cells if c == "p"
                  and re.fullmatch(r"func_[0-9A-Fa-f]{8}", n)
                  and f"0x{int(n[5:], 16):08X}" in psyq_names)
    plabel = f"Psy-Q library {counts['p']:,}"
    if named_p:
        plabel += f" ({named_p:,} named)"
    x = 0
    for c, label in (("m", f"matched {counts['m']:,}"),
                     ("o", f"open {counts['o']:,}"),
                     ("s", f"awaits 2.8.1-era compiler {counts['s']:,}"),
                     ("p", plabel)):
        svg.append(f'<g class="f {c}"><rect x="{x}" y="{leg_y}"/></g>')
        svg.append(f'<text x="{x + 15}" y="{leg_y + 9}" class="sub">{label}</text>')
        x += 15 + int(len(label) * 6.3) + 22
    svg.append("</svg>")

    Path(args.out).write_text("\n".join(svg) + "\n")

    cell_dir = ROOT / CELL_DIR
    cell_dir.mkdir(parents=True, exist_ok=True)
    for c, rect in CELL_RECTS.items():
        (cell_dir / f"{c}.svg").write_text(
            f'<svg xmlns="http://www.w3.org/2000/svg" width="14" height="14">{rect}</svg>\n')

    rows_html = []
    for i in range(0, total, cols):
        row = []
        for n, c in cells[i:i + cols]:
            tip = f"{n} · {STATUS_LABEL[c]}"
            if c == "p" and re.fullmatch(r"func_[0-9A-Fa-f]{8}", n):
                sdk = psyq_names.get(f"0x{int(n[5:], 16):08X}")
                if sdk:
                    tip = f"{n} = {sdk['name']} · {STATUS_LABEL[c]} (SDK 4.5)"
            if c == "m":
                row.append(f'<a href="src/{n}.c" title="{tip}">'
                           f'<img src="{CELL_DIR}/m.svg"></a>')
            else:
                row.append(f'<img src="{CELL_DIR}/{c}.svg" title="{tip}">')
        rows_html.append("".join(row))
    block = (f"{GRID_BEGIN}\n![Decompilation progress](progress.svg)\n\n"
             "<sub>" + "<br>\n".join(rows_html) + "</sub>\n" + GRID_END)

    readme_path = ROOT / "README.md"
    readme = readme_path.read_text()
    if GRID_BEGIN in readme:
        head, rest = readme.split(GRID_BEGIN, 1)
        readme = head + block + rest.split(GRID_END, 1)[1]
    else:
        readme = readme.replace("![Decompilation progress](progress.svg)", block, 1)
    readme_path.write_text(readme)

    print(f"progress: {counts['m']:,} matched / {total:,} "
          f"(open {counts['o']:,}, split {counts['s']:,}, Psy-Q {counts['p']:,}) "
          f"-> {args.out} + README grid")


# ==============================================================================
# build-disc: playable disc image with the built EXE injected
# ==============================================================================

GAME_DIR = ROOT / "Ape Escape (Europe)"
SRC_BIN = GAME_DIR / "Ape Escape (Europe).bin"
BUILT_EXE = ROOT / "build" / "SCES_015.64"
# DuckStation ignores [bracketed] suffixes when parsing titles, so the tag goes first
DISC_NAME = "Recomp Ape Escape (Europe)"  # folder + basename of the .bin/.cue/.sbi

# EDC/ECC for MODE2 Form 1 raw sectors (standard CD-ROM XA algorithm)
_EDC_LUT = []
for _i in range(256):
    _x = _i
    for _ in range(8):
        _x = (_x >> 1) ^ (0xD8018001 if _x & 1 else 0)
    _EDC_LUT.append(_x)

_ECC_F = [0] * 256
_ECC_B = [0] * 256
for _i in range(256):
    _j = ((_i << 1) ^ (0x11D if _i & 0x80 else 0)) & 0xFF
    _ECC_F[_i] = _j
    _ECC_B[_i ^ _j] = _i


def _edc(data):
    v = 0
    for b in data:
        v = (v >> 8) ^ _EDC_LUT[(v ^ b) & 0xFF]
    return v


def _ecc_block(src, major_count, minor_count, major_mult, minor_inc):
    size = major_count * minor_count
    dest = bytearray(major_count * 2)
    for major in range(major_count):
        index = (major >> 1) * major_mult + (major & 1)
        ecc_a = ecc_b = 0
        for _ in range(minor_count):
            t = src[index]
            index += minor_inc
            if index >= size:
                index -= size
            ecc_a ^= t
            ecc_b ^= t
            ecc_a = _ECC_F[ecc_a]
        ecc_a = _ECC_B[_ECC_F[ecc_a] ^ ecc_b]
        dest[major] = ecc_a
        dest[major + major_count] = ecc_a ^ ecc_b
    return dest


def _rebuild_sector(sector, data2048):
    """Replace the 2048-byte data area of a raw MODE2 Form1 sector; fix EDC+ECC."""
    s = bytearray(sector)
    s[DATA_OFFSET : DATA_OFFSET + DATA_SIZE] = data2048
    # EDC over subheader+data (bytes 16..2071), stored LE at 2072
    s[2072:2076] = struct.pack("<I", _edc(s[16:2072]))
    # ECC over header+subheader+data+EDC with the 4-byte header zeroed (Form 1);
    # Q parity is computed over that region PLUS the P parity
    body = bytes(4) + bytes(s[16:2076])
    p = _ecc_block(body, 86, 24, 2, 86)
    q = _ecc_block(body + p, 52, 43, 86, 88)
    s[2076:2248] = p
    s[2248:2352] = q
    return bytes(s)


def cmd_build_disc(_args):
    exe = BUILT_EXE.read_bytes()
    disc = Disc(SRC_BIN)
    boot, exe_lba, exe_size = locate_boot_exe(disc)
    if len(exe) != exe_size:
        sys.exit(f"build-disc: built EXE is {len(exe)} bytes but the disc slot is {exe_size}")

    out_dir = ROOT / "build" / DISC_NAME
    out_dir.mkdir(parents=True, exist_ok=True)
    out_bin = out_dir / f"{DISC_NAME}.bin"
    print(f"copying disc image ({SRC_BIN.stat().st_size // 1_000_000} MB)...")
    shutil.copyfile(SRC_BIN, out_bin)

    print(f"injecting {boot} at LBA {exe_lba} ({(len(exe) + DATA_SIZE - 1) // DATA_SIZE} sectors)...")
    with open(out_bin, "r+b") as f:
        for i in range(0, len(exe), DATA_SIZE):
            lba = exe_lba + i // DATA_SIZE
            f.seek(lba * SECTOR_RAW)
            sector = f.read(SECTOR_RAW)
            chunk = exe[i : i + DATA_SIZE].ljust(DATA_SIZE, b"\0")
            f.seek(lba * SECTOR_RAW)
            f.write(_rebuild_sector(sector, chunk))

    # cue references the renamed bin; sbi (LibCrypt) must share the cue's basename
    cue_text = (GAME_DIR / (SRC_BIN.stem + ".cue")).read_text()
    (out_dir / f"{DISC_NAME}.cue").write_text(cue_text.replace(SRC_BIN.name, f"{DISC_NAME}.bin"))
    sbi = GAME_DIR / (SRC_BIN.stem + ".sbi")
    if sbi.exists():
        shutil.copyfile(sbi, out_dir / f"{DISC_NAME}.sbi")

    # self-test: identical EXE must yield an identical disc
    orig_exe = ROOT / "orig" / boot
    if orig_exe.exists() and orig_exe.read_bytes() == exe:
        same = hashlib.sha1(SRC_BIN.read_bytes()).digest() == hashlib.sha1(out_bin.read_bytes()).digest()
        print("self-test vs original disc:",
              "IDENTICAL (EDC/ECC round-trip verified)" if same else "DIFFERS -- EDC/ECC BUG")
        if not same:
            sys.exit(1)
    else:
        print("EXE differs from original -- built a modified disc (as intended)")
    print(f'done: open "{out_dir / (DISC_NAME + ".cue")}" in DuckStation')


# ==============================================================================

def main():
    ap = argparse.ArgumentParser(prog="ape.py", description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)

    p = sub.add_parser("extract-disc")
    p.add_argument("image")
    p.add_argument("outdir")
    p.set_defaults(fn=cmd_extract_disc)

    p = sub.add_parser("fix-delay-slots")
    p.set_defaults(fn=cmd_fix_delay_slots)

    p = sub.add_parser("gen-link")
    p.add_argument("units", nargs="+")
    p.set_defaults(fn=cmd_gen_link)

    p = sub.add_parser("gen-undefined")
    p.set_defaults(fn=cmd_gen_undefined)

    p = sub.add_parser("report-diff")
    p.add_argument("built")
    p.add_argument("orig")
    p.add_argument("map")
    p.set_defaults(fn=cmd_report_diff)

    p = sub.add_parser("extract-func-asm")
    p.add_argument("names", nargs="*")
    p.add_argument("--all", action="store_true")
    p.add_argument("--outdir", default=str(ROOT / "asm" / "funcs"))
    p.set_defaults(fn=cmd_extract_func_asm)

    p = sub.add_parser("decompme")
    p.add_argument("names", nargs="+")
    p.add_argument("--offline", action="store_true",
                   help="skip the API POST; just write the payload files")
    p.set_defaults(fn=cmd_decompme)

    p = sub.add_parser("mizuchi-prep")
    p.add_argument("--as", dest="as_bin", default=None)
    p.set_defaults(fn=cmd_mizuchi_prep)

    p = sub.add_parser("mizuchi-batch")
    p.add_argument("count", nargs="?", type=int, default=10)
    p.add_argument("--rounds", type=int, default=1)
    p.add_argument("--jobs", type=int, default=3,
                   help="concurrent Mizuchi pipelines per pass (default 3; 1 keeps the live UI)")
    p.add_argument("--models", default="claude-sonnet-5:3,claude-fable-5",
                   help="escalation tiers, comma-separated model[:maxRetries]; each tier only "
                        "attempts what the previous one missed (retries default to mizuchi.yaml's)")
    p.add_argument("--no-wait-limit", action="store_true",
                   help="abort when the usage limit is hit instead of sleeping until it resets")
    p.add_argument("--names", nargs="*", default=None,
                   help="batch these specific functions instead of easiest-first")
    p.add_argument("--no-merge", action="store_true",
                   help="leave matches on mizuchi/* branches (land later with mizuchi-merge)")
    p.add_argument("--retry-failed", action="store_true",
                   help="ignore the skip-list of previously failed functions")
    p.set_defaults(fn=cmd_mizuchi_batch)

    p = sub.add_parser("mizuchi-status")
    p.set_defaults(fn=cmd_mizuchi_status)

    p = sub.add_parser("mizuchi-merge")
    p.set_defaults(fn=cmd_mizuchi_merge)

    p = sub.add_parser("psyq-match")
    p.add_argument("--libs", default=os.environ.get(
        "PSYQ_LIBS", str(Path.home() / "ape-tools" / "psyq" / "v45" / "LIB")),
        help="Psy-Q SDK LIB directory (default: ~/ape-tools/psyq/v45/LIB, "
             "the 4.5 set the game's libraries match)")
    p.set_defaults(fn=cmd_psyq_match)

    p = sub.add_parser("progress")
    p.add_argument("--out", default=str(ROOT / "progress.svg"))
    p.set_defaults(fn=cmd_progress)

    p = sub.add_parser("build-disc")
    p.set_defaults(fn=cmd_build_disc)

    args = ap.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
