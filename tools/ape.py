#!/usr/bin/env python3
"""ape.py — all build machinery for the Ape Escape decomp, in one file.

build.sh drives the per-build subcommands; the rest are on-demand helpers:

  extract-disc <image.bin> <outdir>   pull the boot EXE out of the disc image
                                      (--all also carves the overlays by LBA)
  image-vars [KEY]                    shell vars describing an image (build.sh)
  image-keys                          every buildable image key, main first
                                      (build.sh all)

$APE_IMAGE selects which code image every geometry-reading subcommand works on
(main by default; build.sh takes it from its `image` argument, falling back to an
inherited $APE_IMAGE -- it used to export `main` over the caller's). Overlay output
is kept separate from the main EXE's -- asm/funcs.<key>/ and $APE_BUILD -- because
mizuchi-prep deletes any per-function dump not belonging to the image it preps.
  bns-segments                        split KKIIDDZZ.BNS into its ~50 modules
                                      and recover each one's load address from
                                      its own jal targets -> tools/bns_segments.json
                                      (modules too small for that test take an
                                      address measured in PCSX-Redux, listed in
                                      BNS_RUNTIME_LOADS: confidence 'runtime')
  bns-carve --image bns.<OFFSET>      carve one of those modules out of the
                                      container into orig/, where it is an
                                      ordinary header-less image the rest of
                                      the build treats like any other
  disasm --image KEY [--verify]       disassemble a code image to asm/<key>.s
                                      (spimdisasm), --verify proves it
                                      reassembles byte-identical
                                      (tools/spim_symbols/<key>.txt, when
                                      present, gives spimdisasm the real
                                      function starts)
  asm-sync                            make every asm/<key>.s agree with its
                                      tools/asm_layout/<key>.txt (build.sh runs
                                      it): generate missing dumps from orig/,
                                      capture hand edits into the layout,
                                      regenerate after the layout changed.
                                      The dumps are the game disassembled, so
                                      they are gitignored; the layouts (labels,
                                      directives, comments + how to rebuild each
                                      line from the disc bytes) are committed
  asm-layout --image KEY | --all      capture a dump into its layout
  asm-regen --image KEY | --all       rebuild a dump from its layout, dropping
                                      uncaptured edits
  src-layout [--dry-run]              move every src/ file to the folder
                                      tools/images.json + tools/src_layout.json
                                      give it (subsystem folders by name prefix,
                                      named BNS module folders) and rewrite every
                                      path and Markdown link that names one
  expand-macros                       stdin->stdout asm filter (period-correct gas
                                      div traps + `move`, the two nops between an
                                      mflo/mfhi and a directly following mult/div
                                      that gas 2.42 omits, plus, where images.json
                                      says so, the ASPSX nop after a div's mflo
                                      (div_mflo_nop) and the load-delay nop placed
                                      after a label rather than before it
                                      (load_nop_after_label; the mflo/mfhi ->
                                      mult/div padding follows the same rule
                                      there), and a label on
                                      cc1's reorder-mode abs branch so its delay
                                      slot stays a nop as on the disc, and a
                                      noreorder fence on the one instruction
                                      between a noreorder jal/j + delay-slot
                                      block and a reorder-mode branch, which
                                      GAS 2.6 never moved into that slot);
                                      --gp (a -G8 unit) also spells out a store
                                      to a symbol of unknown size as lui $at +
                                      %lo, without gas 2.42's relaxation nop; the
                                      cc1 2.8.1 pipeline
  reorder-epilogue                    stdin->stdout cc1 filter for the maspsx-ep
                                      and gas-ep assembler families: the noreorder
                                      `j $31` + `addu $sp` epilogue back to reorder
                                      form, so the jump's delay slot stays empty
                                      (mini3); the stack adjust may be an
                                      immediate or, past 32 KB, a register
  sink-restores                       stdin->stdout cc1 filter for the
                                      `sink_restores` pin: the last block's
                                      callee-saved restores sink back down to
                                      the stack pop (mini3; per function only)
  maspsx-label-nop                    stdin->stdout maspsx-output filter: the
                                      load-delay nop maspsx puts after a label
                                      goes back above it, except on images.json
                                      load_nop_after_label images (mini1/mini2);
                                      build.sh runs it after every maspsx unit
  dbr-epilogue                        stdin->stdout cc1 filter for units pinned
                                      with -fno-delayed-branch: a $31-only
                                      return back to 2.7.2's delayed-branch
                                      form (lw $31 / last body insn / j $31 /
                                      addu $sp), the one reorg fill the
                                      targets keep (mini3; per function only)
  stabs-fixup                         stdin->stdout asm filter: hoist cc1 -gstabs+
                                      output clear of the instruction stream so it
                                      cannot cost delay slots; APE_DEBUG=1 build.sh
  cc-config [name] [--assembler]      compiler flags or assembler family: `<version>
                                      <flags>` (or `<gas|gas-ep|maspsx|maspsx-ep> <-G flag>
                                      [dbr-epilogue] [sink-restores] [expand-div]`,
                                      the last three and an `assembler_g` -G
                                      override being per-function pipeline pins;
                                      a pin's flags may end in extra cc1 flags
                                      from PIN_CC1_FLAGS: -fno-delayed-branch, and
                                      a psyq4.x pin's also from PSYQ_PIN_CC1_FLAGS:
                                      -mmips-as), or
                                      one line per src/**/*.c unit (build.sh and
                                      mizuchi.yaml read this); audited assignment
                                      (incl. the -fno-schedule-insns, gp
                                      -mno-split-addresses and -mhard-float
                                      loop-hoisting pins, the latter also on
                                      2.7.2 as macro-hoist) > gp-relative
                                      target (`($gp)` in its asm: 2.8.1 -O2 -G8,
                                      assembler -G8) > 2.8.1 default >
                                      target-asm heuristic (mini3, bns.0CF000);
                                      a pin may also name a PINNED_COMPILERS
                                      version with any camp's flags: 2.95.2
                                      (native) or psyq4.1/4.3/4.4/4.6 (the
                                      original CC1PSX.EXE via win32emu)
  check-c [--all-images]              reject new explicit asm/register bindings
  gen-link <unit.mas.s ...>           generate split asm + linker script + map
                                      (a switch function's jump table is placed
                                      from .rodata.<fn> at its original address,
                                      cut at the first word that is not a target
                                      inside the function -- a dlabel span also
                                      holds the align pad and whatever data the
                                      disassembler could not tell from a case;
                                      a function's later tables, pads included,
                                      extend that one section, and with two or
                                      more it ends on an 8-byte boundary, the
                                      size GNU as pads that section to)
  gen-undefined                       stdin(nm)->stdout linker defs for external syms (address-named, or SDK names via psyq_names)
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
                                      Psy-Q lib region, and hand-asm/data-as-code
                                      — but GTE code is NOT hand asm: COP2 data
                                      moves alone no longer disqualify a pick);
                                      --jobs concurrent pipelines, --models
                                      escalation tiers (Opus alone by default —
                                      cheap-first landed nothing on retries);
                                      usage-limit outages sleep until the reset
                                      and their picks stay eligible; API policy
                                      refusals are skip-listed (deterministic,
                                      and the skip-list is keyed <image>:<name>
                                      because BNS modules share address slots);
                                      refuses to start if the image's asm is
                                      not committed (the integrator verifies in
                                      a worktree branched from HEAD)
  mizuchi-status                      is a batch running, round progress, totals
  mizuchi-merge                       land any leftover mizuchi/* match branches
  jtbl-recover                        land switch functions objdiff cannot score
                                      (its table is .rodata, objdiff compares
                                      .text) — build.sh rules on each one
  psyq-match [--image KEY]            identify the Psy-Q lib region against
                                      SDK 4.5 objects with a relink proof;
                                      --image targets an overlay (mini1/2/3,
                                      bns), which link their own copy of the
                                      SDK; the header-less bns solves each
                                      placement's load address out of its own
                                      jal sites instead of being given one;
                                      writes psyq_names.json (grid tooltips)
                                      + psyq_link.json (gen-link relinks all
                                      139 modules from the SDK objects at
                                      build time); --include-matched --dry-run
                                      hunts for SDK modules hidden behind
                                      hand-written C
  psyq-funcs [--image KEY ...] [--dry-run]
                                      per-FUNCTION SDK linking where the
                                      image lays a module out differently
                                      from every SDK build (so psyq-match can
                                      never place it): each open function is
                                      matched against every SDK function
                                      slice and relink-proved on its own;
                                      rows land in the image's psyq_link file
                                      (a `function` object), which gen-link,
                                      progress and mizuchi-prep then treat as
                                      SDK-linked like any module
  usa-symbols <RAMAddress.py> <SCUS_944.23>
                                      port the Archipelago randomiser's USA RAM
                                      labels onto PAL. The PAL<-USA data delta
                                      is not one constant, so it is MEASURED:
                                      lui/%lo pairs read out of both builds for
                                      every function present in each. Names are
                                      third-party and unverified; the address
                                      port is not -> tools/archipelago_ram.json
  verified                            README "Names verified" table + verified.svg: every
                                      function / struct field / global by its strongest name
                                      evidence (proven in game, outside source, seen running,
                                      code only, unnamed); ledger experiments/runtime/verified.tsv,
                                      coverage experiments/runtime/coverage/*.tsv; an unnamed
                                      field no code references is counted apart (never referenced)
                                      ; an overlay global in a shared header counts under its users' images
  field-uses                          experiments/runtime/field-uses.tsv: every (struct, field)
                                      some C file reads or writes by name, from clang's AST
                                      (build.sh runs it before verified when clang is installed)
  progress                            regenerate the README's progress table and docs/progress/
                                      and docs/progress/<image>.md. Every image
                                      is read from its OWN disassembly (asm-sync) and
                                      psyq_link file, so one run draws all five
                                      and the output does not depend on
                                      $APE_IMAGE. Percentages count GAME code
                                      only -- Psy-Q SDK functions are linked
                                      from Sony's objects, not decompiled, and
                                      are reported in their own column, and
                                      so is handwritten asm (crt0/COP0, listed
                                      in tools/handwritten_asm.json). The
                                      per-function grids (hover for name,
                                      matched cells link to their src/ file)
                                      live under docs/progress/ because five
                                      grids is ~560 KB of markup and GitHub
                                      stops rendering a file past 512 KB
  build-disc                          playable disc image with the built EXE injected

Compatible with Python 3.9 (system python on macOS).
"""
import argparse
import bisect
import collections
import concurrent.futures
import functools
import hashlib
import json
import math
import os
import re
import shutil
import struct
import subprocess
import tempfile
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

# Where the build tree lives, relative to ROOT. $APE_BUILD lets the debug build
# (APE_DEBUG=1 bash build.sh) use build/debug/ instead, so its intermediates and
# its ELF cannot clobber the ordinary build's. Paths inside the generated linker
# script have to stay relative -- ld runs from ROOT.
BUILD_REL = os.environ.get("APE_BUILD", "build")
BUILD = ROOT / BUILD_REL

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
    if not getattr(args, "all", False):
        return
    # The overlays are not reachable through SYSTEM.CNF -- they are loaded by
    # the game at runtime -- so they are carved by the LBA/size recorded in
    # tools/images.json. KKIIDDZZ.BNS has no PS-EXE header (it is a container
    # of separately-loaded modules), so it is written without the magic check.
    for img in images():
        if img["key"] == "main":
            continue
        data = disc.read_extent(img["lba"], img["size"])
        out = outdir / img["file"]
        out.write_bytes(data)
        if data[:8] == b"PS-X EXE":
            _pc, _gp, t_addr, t_size = psx_exe_geometry(data)
            note = f"text 0x{t_addr:08X} + 0x{t_size:X}"
        else:
            note = "no PS-EXE header (raw container)"
        print(f"wrote {out} ({len(data)} bytes, {note})")


# ==============================================================================
# expand-macros: tested historical GNU macro encodings
# ==============================================================================
# Two gas macros drifted between the 1990s assembler and binutils 2.42:
#
#   div/rem   The original expands to the divisor check *after* the divide
#             (div / bnez / nop / break 7) plus, for signed division, an
#             $at-based -1 vs 0x80000000 overflow check ending in break 6.
#             Modern gas places div in the bnez branch delay slot instead, so
#             the shape can never come out of the pinned assembler -- every one
#             of the game's 86 div sites carries the original form.
#   move      1990s gas spelled it `addu rd,rs,$zero`; modern gas emits
#             `or rd,rs,$zero`. Same semantics, different opcode.
#
# Expanding here (rather than patching binutils) keeps the toolchain stock.
# The div sequences are emitted inside an explicit .set noreorder/nomacro
# region and restore whatever mode was in effect, so a div inside one of cc1's
# own noreorder blocks cannot silently re-enable reordering.

RE_MOVE = re.compile(r"^(\s*)move\t(\$\w+),(\$\w+)\s*$")
RE_DIV = re.compile(r"^\s*(div|divu|rem|remu)\t(\$\w+),(\$\w+),(\$\w+)\s*$")


# ==============================================================================
# stabs-fixup: keep cc1's -gstabs+ output from changing the instruction stream
# ==============================================================================
# The debug build (APE_DEBUG=1) compiles with -gstabs+ rather than -g. -g on
# these COFF-targeted compilers puts the types and locals in `.def`/`.scl`/
# `.endef` records that GNU as built for elf32-tradlittlemips rejects outright,
# so they had to be thrown away and the debug build was line-info-only. stabs
# rides ordinary `.stabs`/`.stabn` directives that the ELF assembler assembles
# into .stab/.stabstr, so structs, typedefs, parameters and locals all survive.
#
# What does NOT survive contact with the assembler is stabs' *placement*. cc1
# interleaves the line stabs with the code, and both halves of that break the
# byte-identical build:
#
#   * `$LM<n>:` labels. A label between a jump and the following instruction
#     stops the assembler filling the branch delay slot, so it emits `jr $ra;
#     nop` and keeps the real instruction after — four bytes too many.
#   * the `.stabn` directives themselves. Emitting one switches to the .stab
#     section and back, which flushes the pending delay slot the same way. This
#     is why dropping the labels alone is not enough: func_8009EB8C still came
#     out 0xD8 -> 0xDC and the link failed on a section overlap.
#
# Both are positional problems, and stabs does not actually need the position:
# every stab carries its own address operand. So the stabs get hoisted out of
# the instruction stream to the end of the unit, in unchanged order (order is
# what gdb's stabs reader cares about — N_SO, then N_FUN, then N_SLINE
# ascending), and the labels become `LM1 = .` symbol assignments. An assignment
# pins the symbol to exactly the same address but does not go through the
# assembler's label path, so it never inhibits reorder.
#
# That has to happen at two different points in the pipeline, hence --hide and
# --show, because maspsx wants the opposite of what the assembler wants:
#
#   --hide, straight after cc1. maspsx decides where load-delay nops go by
#     looking at the next instruction, and it does not recognise `$LM4:` as a
#     label — the `$` fools it, so it reads the label as the next instruction,
#     concludes there is no interlock and emits `#nop`. func_80016E88 came out
#     four bytes short and, worse, missing a real nop. Renaming the debug labels
#     to `LM4:` is enough: that form maspsx skips correctly, exactly as it
#     already skips the `$L1:` branch targets around it. The stabs themselves go
#     to the end of the unit here, out of maspsx's way entirely.
#   --show, after gen-link and before the assembler, where the label form is
#     the problem rather than the fix, so the labels become assignments.
#
# The result assembles to the same bytes as a plain -O2 build with a full .stab
# section attached. build.sh checks that on every debug build rather than
# trusting it.

RE_STAB = re.compile(r"^\s*\.stab[sn]\s")
# only cc1's *debug* labels; $L1/$L2 branch targets must keep their names
RE_DEBUG_SYM = re.compile(r"\$L(M\d+|BB\d+|BE\d+|scope\d+|text\d+)\b")
RE_DEBUG_LABEL = re.compile(r"^(L(?:M\d+|BB\d+|BE\d+|scope\d+|text\d+)):\s*$")
RE_LABEL_ASSIGN = re.compile(r"^L[A-Za-z0-9_]+ = \.$")
RE_STABS_ARRAY_INDEX = re.compile(r"=ar0;")
RE_IGNORABLE = re.compile(r"^\s*(#|$)")           # comment or blank
RE_JUMP = re.compile(r"^\s+(j|jr|jal|jalr|b|b[a-z]{2,4})\s")


def cmd_stabs_fixup(args):
    body, stabs = [], []
    for line in sys.stdin.read().splitlines():
        if args.hide:
            line = RE_DEBUG_SYM.sub(r"L\1", line)
            # cc1 types most array subscripts as `ar0;lo;hi;` -- stabs type 0,
            # which it never defines (it uses the correct `ar1;`, int, only
            # sometimes). gdb 12 does not tolerate the dangling reference: it
            # asserts in create_range_type and takes the session down. Type 1 is
            # int in every unit cc1 emits, so point the subscripts at that.
            line = RE_STABS_ARRAY_INDEX.sub("=ar1;", line)
        if RE_STAB.match(line):
            stabs.append(line.strip())
            continue
        m = None if args.hide else RE_DEBUG_LABEL.match(line)
        body.append(f"{m.group(1)} = ." if m else line)

    # An assignment sitting between an instruction and a following jump still
    # costs the delay slot: the assembler will not move an instruction across a
    # symbol pinned to that address, so it fills with nop and the function grows
    # (7 of 652 units, func_8006617C among them). Hoisting the assignment above
    # that instruction frees the swap, and the symbol still lands on the jump --
    # the swap keeps both addresses, it only exchanges what sits at them.
    # cc1 opens the unit in `.text`, and gen-link moves the function into its own
    # `.text.<name>` section further down -- so the assignments cc1 emitted before
    # that point (Ltext0, and LM1 for the function's opening line) land in .text,
    # which the linker script discards, and resolve to 0. gdb then reads the whole
    # unit's line table as starting at address 0 and drops it. Move them across.
    if not args.hide:
        sect = next((i for i, l in enumerate(body)
                     if l.lstrip().startswith(".section .text.")), None)
        if sect is not None:
            moved = [l for l in body[:sect] if RE_LABEL_ASSIGN.match(l)]
            body = [l for l in body[:sect] if not RE_LABEL_ASSIGN.match(l)] \
                + [body[sect]] + moved + body[sect + 1:]

        for i, line in enumerate(body):
            if not RE_LABEL_ASSIGN.match(line):
                continue
            nxt = next((j for j in range(i + 1, len(body))
                        if not RE_IGNORABLE.match(body[j])), None)
            if nxt is None or not RE_JUMP.match(body[nxt]):
                continue
            prev = next((j for j in range(i - 1, -1, -1)
                         if not RE_IGNORABLE.match(body[j])), None)
            if prev is None or RE_LABEL_ASSIGN.match(body[prev]) \
                    or body[prev].lstrip().startswith("."):
                continue                          # nothing movable to hoist over
            body.insert(prev, body.pop(i))

    print("\n".join(body))
    print("\n".join(stabs))


RE_REG = re.compile(r"\$\w+")
_STORE_OPS = {"sb", "sh", "sw", "swl", "swr", "swc1", "swc2"}


def _insn_reads(line):
    """Registers an instruction line reads: every operand of a store, branch,
    jump or coprocessor move, every operand but the destination otherwise."""
    parts = line.strip().split(None, 1)
    if not parts:
        return set()
    op = parts[0]
    regs = [RE_REG.findall(o) for o in (parts[1].split(",") if len(parts) > 1 else [])]
    if op in _STORE_OPS or op.startswith("b") or op in ("jr", "jalr", "mtc0", "mtc2", "ctc2"):
        return {r for rs in regs for r in rs}
    return {r for rs in regs[1:] for r in rs}


def _add_div_mflo_nops(out, div_mf):
    """ASPSX treats the mflo/mfhi that ends its div expansion like a load:
    when the next instruction reads the quotient it inserts a nop. MINI1 and
    MINI2 show the shape in 22 open functions and NO function in either image
    reads a div result directly (2026-09-16), while main, mini3 and the BNS
    modules do (9 matched main units), so it is per image: images.json
    "div_mflo_nop". GNU as never inserts it, so it is added here, scanning
    past labels and directives the way an assembler's hazard check does."""
    for idx, rd in reversed(div_mf):
        j = idx + 1
        while j < len(out):
            t = out[j].strip()
            if not t or t.startswith("#") or t.startswith(".") or t.endswith(":"):
                j += 1
                continue
            break
        if j < len(out) and rd in _insn_reads(out[j]):
            out.insert(idx + 1, "\tnop")


_HILO_WRITE_OPS = {"mult", "multu", "div", "divu", "mthi", "mtlo"}


def _add_hilo_nops(out):
    """The R3000 leaves an mflo/mfhi result undefined when a mult/div issues
    within the next two slots, and the game's assembler padded that gap in
    every image: of the 400+ mult/div sites that follow an mflo/mfhi on the
    disc none is closer than two slots (survey 2026-09-16). GNU as 2.42 pads
    only the one-apart case (`mflo; x; div` gets its nop) and lets a directly
    following mult/div through untouched, so the back-to-back case is padded
    here. Directives are skipped, a label ends the scan, and nops already in
    the gap count towards the two."""
    i = 0
    while i < len(out):
        parts = out[i].split()
        if parts and parts[0] in ("mflo", "mfhi"):
            j, nops = i + 1, 0
            while j < len(out):
                t = out[j].strip()
                if not t or t.startswith("#") or t.startswith("."):
                    j += 1
                    continue
                if t == "nop":
                    nops += 1
                    j += 1
                    continue
                break
            if (j < len(out) and not out[j].strip().endswith(":")
                    and out[j].split()[0] in _HILO_WRITE_OPS and nops < 2):
                out[i + 1:i + 1] = ["\tnop"] * (2 - nops)
                i += 2 - nops
        i += 1


_LOAD_OPS = {"lw", "lh", "lhu", "lb", "lbu", "lwl", "lwr", "lwc2", "mfc2", "cfc2"}


def _add_label_load_nops(out):
    """MINI1/MINI2's assembler inserts a load-delay nop in front of the
    consuming instruction, so when a label sits between the load and its
    consumer the nop lands after the label; GNU as puts it before the label,
    which moves every branch to that label one instruction later (mini2
    func_8010D8FC assembled to the same bytes but for one jump target).
    Survey 2026-09-16: 33 such sites in MINI1/MINI2, every one nop-after-
    label; the 26 in BNS and MINI3 are all nop-before-label, so it is per
    image: images.json "load_nop_after_label". With the nop already in place
    GNU as sees no hazard and adds nothing of its own."""
    i = 0
    while i < len(out):
        parts = out[i].split()
        if parts and parts[0] in _LOAD_OPS and len(parts) > 1:
            rd = parts[1].split(",")[0]
            j, labels = i + 1, 0
            while j < len(out):
                t = out[j].strip()
                if not t or t.startswith("#"):
                    j += 1
                    continue
                if t.endswith(":"):
                    labels += 1
                    j += 1
                    continue
                if t.startswith("."):
                    j += 1
                    continue
                break
            if (labels and j < len(out) and out[j].split()[0] != "nop"
                    and rd in _insn_reads(out[j])):
                out.insert(j, "\tnop")
                i = j
        i += 1


def _add_label_hilo_nops(out):
    """The HI/LO counterpart of _add_label_load_nops: on the same images the
    game's assembler put the mflo/mfhi -> mult/div padding in front of the
    mult/div, after any label in the gap, where GNU as pads before the label.
    mini1 func_8010CD7C (`mflo; sll; $L: div`, the label a merged tail both
    branches jump to) assembled to the same words but for one jump target a
    word late. The missing nops go after the last label; with them in place
    GNU as sees no hazard and adds nothing."""
    i = 0
    while i < len(out):
        parts = out[i].split()
        if parts and parts[0] in ("mflo", "mfhi"):
            j, gap, labels = i + 1, 0, 0
            while j < len(out) and gap < 2:
                t = out[j].strip()
                if not t or t.startswith("#") or t.startswith("."):
                    j += 1
                    continue
                if t.endswith(":"):
                    labels += 1
                    j += 1
                    continue
                if t.split()[0] in _HILO_WRITE_OPS:
                    break
                gap += 1
                j += 1
            if (labels and gap < 2 and j < len(out)
                    and out[j].split()[0] in _HILO_WRITE_OPS):
                out[j:j] = ["\tnop"] * (2 - gap)
                i = j + (2 - gap)
        i += 1


RE_ABS_BRANCH = re.compile(r"^\s*(bgez|bltz)\t(\$\w+),1f\s*$")
RE_ABS_NEG = re.compile(r"^\s*subu\t(\$\w+),\$0,(\$\w+)\s*$")


def _no_fill_abs(out):
    """cc1's abssi2 template is a reorder-mode `bgez $r,1f` / `subu $r,$0,$r` /
    `1:`, the one branch it leaves for the ASSEMBLER to fill. The game's
    assembler never did: all 161 such sites on the disc (every image) have a
    nop in the slot, including ones whose preceding instruction is freely
    swappable (bns.09C000 func_801420E8's `lui $3,%hi(D_800EC2C4)`, main
    func_80049614's `sw`, func_80068C20's `addu`) -- survey 2026-09-24. GNU as
    2.42 swaps that instruction into the slot whenever it legally can, so a
    label is placed on the branch: gas never swaps across one, still inserts
    any hazard nop it needs, and the label is unreferenced. No matched unit
    changes: GNU as had filled none of the 39 abs slots in matched gas-family
    code, since each one's preceding instruction was unswappable anyway."""
    reorder, n, i = True, 0, 0
    while i < len(out):
        t = out[i].strip()
        if t in (".set\treorder", ".set reorder"):
            reorder = True
        elif t in (".set\tnoreorder", ".set noreorder"):
            reorder = False
        m = RE_ABS_BRANCH.match(out[i])
        if reorder and m and i + 1 < len(out):
            k = RE_ABS_NEG.match(out[i + 1])
            if k and k.group(1) == k.group(2) == m.group(2):
                out.insert(i, f".Labsnofill{n}:")
                n += 1
                i += 1
        i += 1


RE_SYM_STORE = re.compile(r"^(\s*)(sw|sh|sb|swl|swr)\t(\$\w+),([A-Za-z_.$][\w.$]*)([+-]\d+)?\s*$")
RE_SYM_DECL = re.compile(r"^\s*\.(?:extern|comm|lcomm)\s+([\w.$]+)")
RE_SYM_DEF = re.compile(r"^([\w.$]+):")


def _expand_gp_sym_stores(out):
    """A -G8 unit's store to a symbol cc1 gave no `.extern` size (a large or
    section-pinned extern) is a relaxable macro to gas 2.42: it might still be
    one gp-relative instruction, so gas treats it as if it were and pads a
    load-delay nop between `lwr $14,...` and `swl $14,sym`. The game's assembler
    never did -- mini1 func_80112690's two struct copies into D_80140384 are
    `lwr $14; lui $at; swl $14` with no nop (gas at -G0 agrees). Spelling the
    macro out as the `lui $at,%hi` + `%lo($at)` pair it becomes anyway drops only
    that nop. The label after it keeps the store out of a following branch's
    delay slot: at -G8 gas never fills a slot from a relaxable macro, but it
    would from the plain store. At -G0 gas does fill from the macro, so this is
    -G8 only (expand-macros --gp). Symbols with a declared size or defined in
    the unit stay macros: those are the gp-relative ones."""
    known = set()
    for line in out:
        m = RE_SYM_DECL.match(line) or RE_SYM_DEF.match(line)
        if m:
            known.add(m.group(1))
    reorder, at, macro, n, i = True, True, True, 0, 0
    while i < len(out):
        t = out[i].strip()
        if t in (".set\treorder", ".set reorder"):
            reorder = True
        elif t in (".set\tnoreorder", ".set noreorder"):
            reorder = False
        elif t in (".set\tat", ".set at"):
            at = True
        elif t in (".set\tnoat", ".set noat"):
            at = False
        elif t in (".set\tmacro", ".set macro"):
            macro = True
        elif t in (".set\tnomacro", ".set nomacro"):
            macro = False
        m = RE_SYM_STORE.match(out[i])
        if m and reorder and at and macro and m.group(4) not in known \
                and not m.group(4).startswith(("$", ".")):
            ind, op, rt, sym, off = m.groups()
            x = sym + (off or "")
            out[i:i + 1] = ["\t.set\tnoat", f"{ind}lui\t$at,%hi({x})",
                            f"{ind}{op}\t{rt},%lo({x})($at)", "\t.set\tat",
                            f".Lgpstore{n}:"]
            n += 1
            i += 4
        i += 1


# ==============================================================================
# reorder-epilogue: the "maspsx-ep" / "gas-ep" assembler families' cc1 filter
# ==============================================================================
# Our cc1 2.8.1 writes every frame-popping return as an explicit noreorder
# block with the stack adjust in the jump's delay slot:
#     .set noreorder / .set nomacro / j $31 / addu $sp,$sp,N / .set macro / .set reorder
# Much of mini3's game code was built by a compiler that left the epilogue to
# the assembler instead (`addiu sp; jr ra; nop` in the target -- ASPSX does not
# fill it), while agreeing with 2.8.1 everywhere else. Rewriting the block to
# plain reorder-mode `addu` + `j $31` and assembling with maspsx reproduces
# those functions byte for byte (mini3 80105014, 80101768, 80105184, 801042A8,
# 2026-09-22). Pinned per function as `assembler: maspsx-ep`. `gas-ep` is the
# same rewrite followed by the gas pipeline (expand-macros + GNU as), which
# fills nothing into a reorder-mode `j $31` either: mini3 80112894 matches only
# as nosplit + gas-ep -- plain nosplit leaves 2 words off, maspsx-ep 13
# (2026-09-23). The stack adjust is an immediate up to 32 KB; a bigger frame
# pops with a register cc1 loaded just above (`addu $sp,$sp,$12`), so the
# operand may be either (mini3 80101B8C, 2026-09-24).
_NOREORDER_EPILOGUE = re.compile(
    r"\t\.set\tnoreorder\n\t\.set\tnomacro\n\tj\t\$31\n"
    r"\t(addu\t\$sp,\$sp,(?:\d+|\$\d+))\n\t\.set\tmacro\n\t\.set\treorder\n")


def cmd_reorder_epilogue(_args):
    sys.stdout.write(_NOREORDER_EPILOGUE.sub(r"\t\1\n\tj\t$31\n", sys.stdin.read()))


# ==============================================================================
# sink-restores: the `sink_restores` pin's cc1 filter
# ==============================================================================
# Our 2.8.1 sched2 interleaves the callee-saved restores (`lw $31`, `lw $16`..
# `$23`, `$30`) with the rest of a function's last block. Many mini3 targets
# keep them grouped instead, straight above the stack pop -- the epilogue as a
# separate textual sequence, not scheduled with the body. This filter moves
# every restore in the block that ends in the noreorder `j $31` / `addu $sp`
# epilogue down to just above it, keeping their relative order and leaving the
# rest of the block untouched. It must run on cc1's output, before
# reorder-epilogue (which removes the pattern it anchors on). Per function
# only: applied globally it breaks 7 of the 60 mini3 units matched before it
# existed (2026-09-23; first matches mini3 80105CDC under maspsx-ep and
# 80112570 under nosplit + gas).
_RESTORE = re.compile(r"\tlw\t\$(31|16|17|18|19|20|21|22|23|30),\d+\(\$sp\)$")
_BLOCK_EDGE = re.compile(r"\t(j|jal|jr|b\w*)\t")


def sink_restores(text):
    out = text.split("\n")
    for i in range(len(out)):
        if not (out[i] == "\t.set\tnoreorder" and i + 3 < len(out)
                and out[i + 2] == "\tj\t$31"
                and out[i + 3].startswith("\taddu\t$sp,$sp,")):
            continue
        j = i - 1                       # back to the block's first instruction
        while j >= 0 and not (out[j].endswith(":") or _BLOCK_EDGE.match(out[j])
                              or out[j].startswith("\t.set")):
            j -= 1
        block = out[j + 1:i]
        out[j + 1:i] = ([x for x in block if not _RESTORE.match(x)]
                        + [x for x in block if _RESTORE.match(x)])
    return "\n".join(out)


def cmd_sink_restores(_args):
    sys.stdout.write(sink_restores(sys.stdin.read()))


# ==============================================================================
# maspsx-label-nop: the load-delay nop on the image's side of a label
# ==============================================================================
# When a label sits between a load and its consumer, maspsx always writes the
# load-delay nop AFTER the label (`lw $2,12($17)` / `$L46:` / `nop` / `sll
# $4,$2,7`). That is MINI1/MINI2's assembler; the one that built BNS, MINI3
# and main put it BEFORE the label (the 2026-09-16 survey: all 26 BNS/MINI3
# sites), as GNU as does -- which is why only the gas side needed
# images.json "load_nop_after_label". The difference is one word inside the
# function but moves every jump to that label: bns.021800 func_801375B4 and
# its siblings bns.02D000 / bns.01D800 func_80136208 match word for word
# under maspsx except for their `j` targets (2026-09-24). On images without
# load_nop_after_label this filter swaps maspsx's inserted nop (it tags it
# `# DEBUG: Reuse of`, and comments the label out a line later) back above
# the label. build.sh runs it after every maspsx family unit; no unit matched
# before it changes.
_MASPSX_SKIPPED_LABEL = re.compile(r"^# (\S+):\s+# DEBUG: skipped$")


def maspsx_label_nop(text):
    if image_by_key(IMAGE_KEY).get("load_nop_after_label"):
        return text
    out = text.split("\n")
    i = 0
    while i + 2 < len(out):
        label = out[i].strip()
        m = _MASPSX_SKIPPED_LABEL.match(out[i + 2].strip())
        if (label.endswith(":") and out[i + 1].startswith("nop # DEBUG: Reuse of ")
                and m and m.group(1) + ":" == label):
            out[i], out[i + 1] = out[i + 1], out[i]
            i += 3
            continue
        i += 1
    return "\n".join(out)


def cmd_maspsx_label_nop(_args):
    sys.stdout.write(maspsx_label_nop(sys.stdin.read()))


# ==============================================================================
# dbr-epilogue: the -fno-delayed-branch pin's cc1 filter
# ==============================================================================
# Some mini3 functions carry no branch delay slot cc1's reorg would have
# chosen: every slot holds exactly what a reorder-mode assembler swaps in from
# above the branch (or a nop), which is what cc1 -fno-delayed-branch + GNU as
# produce. But -fno-delayed-branch also skips reorg's one epilogue job, and
# the targets still have it: 2.7.2's function_epilogue writes the return as
#     .set noreorder / lw $31,N($sp) / <delay insn or nop> / j $31 /
#     addu $sp,$sp,M / .set reorder
# where the delay insn -- filled only when $31 is the one register restored --
# is the last instruction of the body when reorg finds it eligible (one word,
# no $sp, no $31). Without reorg cc1 writes the reorder-mode `X / lw $31 /
# addu $sp / j $31` instead, and GNU as cannot put the stack pop in the jump's
# slot (that would leave `lw $31` right before `j $31`), so it pads with a nop.
# This filter rewrites that tail back into the delayed-branch form. It is
# applied to every unit pinned with -fno-delayed-branch (cc-config
# --assembler prints `dbr-epilogue`), before sink-restores / reorder-epilogue.
# First match: mini3 80114418 (2.7.2 -O2 -G8 -fno-delayed-branch + GNU as,
# 2026-09-24).
_DBR_TAIL = re.compile(
    r"(\tlw\t\$31,-?\d+\(\$sp\)\n)(?:\t#nop\n)?\taddu\t(\$sp,\$sp,\d+)\n\tj\t\$31\n")
_DBR_OPERAND = r"(?:\$\w+|-?(?:0x[0-9a-fA-F]+|\d+)(?:\(\$\w+\))?)"
_DBR_DELAY_OK = re.compile(
    r"\t(?:addu|addiu|subu|and|andi|or|ori|xor|xori|nor|sll|srl|sra|sllv|srlv|"
    r"srav|slt|slti|sltu|sltiu|lui|move|negu|not|sw|sh|sb|mflo|mfhi)\t"
    + _DBR_OPERAND + r"(?:," + _DBR_OPERAND + r")*(?:\t#.*)?$"
    r"|\tli\t\$\w+,-?(?:0x0*[0-9a-fA-F]{1,4}|\d{1,5})(?:\t#.*)?$")


def dbr_epilogue(text):
    """Only the load_only_r31 shape (`lw $31` the one restore) is rewritten;
    a tail with more restores is left to GNU as until a target shows what
    the original did there."""
    out, pos = [], 0
    for m in _DBR_TAIL.finditer(text):
        lines = text[pos:m.start()].split("\n")    # ends with "" after its \n
        prev = lines[-2] if len(lines) >= 2 else ""
        if (_DBR_DELAY_OK.match(prev) and "$sp" not in prev
                and not re.search(r"\$31\b", prev)):
            delay, lines = prev, lines[:-2] + [""]
        else:
            delay = "\tnop"
        out += ["\n".join(lines),
                f"\t.set\tnoreorder\n{m.group(1)}{delay}\n\tj\t$31\n"
                f"\taddu\t{m.group(2)}\n\t.set\treorder\n"]
        pos = m.end()
    out.append(text[pos:])
    return "".join(out)


_UNCOND_JUMP_OPS = {"j", "jal", "jr", "jalr", "b", "bal"}
_BRANCH_OPS = _UNCOND_JUMP_OPS | {
    "beq", "bne", "beqz", "bnez", "blez", "bgtz", "bltz", "bgez", "bltzal", "bgezal",
    "blt", "ble", "bgt", "bge", "bltu", "bleu", "bgtu", "bgeu"}


def _fence_after_noreorder_jump(out):
    """GAS 2.6 never swaps an instruction into a branch's delay slot when the
    instruction two back was assembled under .set noreorder (tc-mips.c
    prev_prev_insn_unreordered). binutils 2.42 keeps the rule
    (history[1].noreorder_p) but clears its history after the delay slot of
    any unconditional jump, jal included -- so for cc1's
        .set noreorder / jal X / li $4,-1 / .set reorder / sw $2,28($16) / jal Y
    2.42 moves the sw into jal Y's slot where the disc keeps `sw; jal Y; nop`
    (mini3 func_80110D90, 2026-09-25). The one reorder-mode instruction
    between such a block and a reorder-mode branch is fenced in its own
    noreorder block here: gas never moves a noreorder instruction (fixed_p)
    and still pads any hazard it leaves for the branch. A label anywhere in
    between already stops the swap under both assemblers, so it ends the
    match. Global, not a pin: it rewrites the text of 107 of the 2,765
    matched gas-family units (mostly where the branch reads the instruction's
    result, so 2.42 could not swap it either) and every image -- main,
    mini1/2/3 and all 43 BNS segments -- stays byte-identical (2026-09-25)."""
    def op(line):
        t = line.strip()
        if not t or t.startswith("#") or t.startswith("."):
            return None
        return t.split()[0]

    def next_insn(k):
        """index of the next instruction from k, or None past a label, a
        .set noreorder or any directive other than a .set"""
        while k < len(out):
            t = out[k].strip()
            if t.endswith(":"):
                return None
            if t in (".set\tnoreorder", ".set noreorder"):
                return None
            if t.startswith(".") and not t.startswith(".set"):
                return None
            if op(out[k]) is not None:
                return k
            k += 1
        return None

    reorder, block, i = True, [], 0
    while i < len(out):
        t = out[i].strip()
        if t in (".set\tnoreorder", ".set noreorder"):
            reorder, block = False, []
        elif t in (".set\treorder", ".set reorder"):
            reorder = True
            if len(block) >= 2 and block[-2] in _UNCOND_JUMP_OPS:
                a = next_insn(i + 1)
                b = next_insn(a + 1) if a is not None else None
                if (a is not None and b is not None and op(out[a]) not in _BRANCH_OPS
                        and op(out[b]) in _BRANCH_OPS):
                    out[a:a + 1] = ["\t.set\tnoreorder", out[a], "\t.set\treorder"]
            block = []
        elif not reorder and op(out[i]) is not None:
            block.append(op(out[i]))
        i += 1


_LOAD_DELAY_OPS = {"lw", "lh", "lhu", "lb", "lbu", "lwl", "lwr"}
# ops whose first register operand is a source, not a destination
_READS_FIRST_OPS = {"sw", "sh", "sb", "swl", "swr", "mult", "multu", "div", "divu",
                    "mthi", "mtlo", "mtc0", "mtc2", "ctc2", "swc2", "teq", "tne"}
_RE_ASM_REG = re.compile(r"\$(?:\d+|[a-z][a-z0-9]*)")


def _fence_load_use_before_branch(out):
    """GAS 2.6 never swaps an instruction into a branch's delay slot when that
    instruction uses the result of the load right before it (it needed the
    load-delay nop in front of it). binutils 2.42 inserts the nop and swaps
    anyway, so for cc1's reorder-mode
        lw $13,12($24) / sw $13,84($sp) / jal func_8008C0FC
    2.42 emits `lw; nop; jal; sw` where the disc keeps `lw; nop; sw; jal; nop`
    (bns.027800 func_8013606C, 2026-09-28). Every other load-use store in a
    branch's delay slot on the disc is either cc1's own fill (a .set noreorder
    block, func_800426E4) or SDK code assembled by ASPSX. The instruction is
    fenced in its own noreorder block, as _fence_after_noreorder_jump does:
    `.set noreorder` first flushes the pending load delay (the same nop), and
    gas never moves a noreorder instruction. A label or any non-.set directive
    in between ends the match."""
    def insn(k):
        t = out[k].strip()
        if not t or t.startswith("#") or t.startswith(".") or t.endswith(":"):
            return None
        parts = t.split(None, 1)
        return parts[0], (parts[1] if len(parts) > 1 else "")

    def next_insn(k):
        while k < len(out):
            t = out[k].strip()
            if t.endswith(":") or (t.startswith(".") and not t.startswith(".set")):
                return None
            if t in (".set\tnoreorder", ".set noreorder", ".set\treorder", ".set reorder"):
                return None
            if insn(k) is not None:
                return k
            k += 1
        return None

    reorder, i = True, 0
    while i < len(out):
        t = out[i].strip()
        if t in (".set\tnoreorder", ".set noreorder"):
            reorder = False
        elif t in (".set\treorder", ".set reorder"):
            reorder = True
        elif reorder and insn(i) is not None and insn(i)[0] in _LOAD_DELAY_OPS:
            dest = _RE_ASM_REG.findall(insn(i)[1])[:1]
            x = next_insn(i + 1)
            b = next_insn(x + 1) if x is not None else None
            if dest and x is not None and b is not None:
                xop, xargs = insn(x)
                regs = _RE_ASM_REG.findall(xargs)
                srcs = regs if xop in _READS_FIRST_OPS else regs[1:]
                if (xop not in _BRANCH_OPS and insn(b)[0] in _BRANCH_OPS
                        and dest[0] in srcs):
                    out[x:x + 1] = ["\t.set\tnoreorder", out[x], "\t.set\treorder"]
        i += 1


def cmd_dbr_epilogue(_args):
    sys.stdout.write(dbr_epilogue(sys.stdin.read()))


def cmd_expand_macros(args):
    out, reorder, n = [], True, 0
    div_mf = []          # (index in out, quotient register) per div expansion
    for line in sys.stdin.read().splitlines():
        if line.strip() in (".set\treorder", ".set reorder"):
            reorder = True
        elif line.strip() in (".set\tnoreorder", ".set noreorder"):
            reorder = False
        m = RE_MOVE.match(line)
        if m:
            indent, rd, rs = m.groups()
            out.append(f"{indent}addu\t{rd},{rs},$zero")
            continue
        m = RE_DIV.match(line)
        # `div $zero,s,t` is a bare divide with no macro expansion; cc1 only
        # emits it for the explicit-check idiom, which must pass through as-is
        if not m or m.group(2) in ("$0", "$zero"):
            out.append(line)
            continue
        op, rd, rs, rt = m.groups()
        raw = "div" if op in ("div", "rem") else "divu"
        mf = "mflo" if op in ("div", "divu") else "mfhi"
        out += [f"\t{raw}\t$zero,{rs},{rt}",
                "\t.set\tnoreorder",
                "\t.set\tnomacro",
                f"\tbnez\t{rt},.Ldiv{n}a",
                "\tnop",
                "\tbreak\t7",
                f".Ldiv{n}a:"]
        if raw == "div":                       # signed: also trap -1 / INT_MIN
            out += ["\t.set\tnoat",
                    "\taddiu\t$at,$zero,-1",
                    f"\tbne\t{rt},$at,.Ldiv{n}b",
                    "\tlui\t$at,0x8000",
                    f"\tbne\t{rs},$at,.Ldiv{n}b",
                    "\tnop",
                    "\tbreak\t6",
                    f".Ldiv{n}b:",
                    "\t.set\tat"]
        out.append("\t.set\tmacro")
        if reorder:
            out.append("\t.set\treorder")
        out.append(f"\t{mf}\t{rd}")
        div_mf.append((len(out) - 1, rd))
        n += 1
    if div_mf and image_by_key(IMAGE_KEY).get("div_mflo_nop"):
        _add_div_mflo_nops(out, div_mf)
    _add_hilo_nops(out)
    _no_fill_abs(out)
    _fence_after_noreorder_jump(out)
    _fence_load_use_before_branch(out)
    if args.gp:
        _expand_gp_sym_stores(out)
    if image_by_key(IMAGE_KEY).get("load_nop_after_label"):
        _add_label_load_nops(out)
        _add_label_hilo_nops(out)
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
# The flags are optional: asm/800.s carries `.section .text, "ax"` but a plain
# `.section .text` is what spimdisasm emits for the overlay dumps. Missing this
# means the first chunk section is never opened and everything ahead of the
# first label stays in an unplaced .text the linker then discards.
RE_SECTION_TEXT = re.compile(r'^\.section \.text\b')
RE_ALIGN = re.compile(r'^\s*\.align\b')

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


# Opcodes the pinned assembler cannot take at -march=mips3, but which are real
# r3000 CODE rather than data-as-code. `rfe` (Return From Exception, COP0)
# exists in MIPS I and was dropped by MIPS III; there is exactly one on the
# whole disc, in an exception handler in bns.00E000. Assembling that segment at
# -march=r3000 instead is not an option: spimdisasm emits `.set gp=64` in every
# dump header, which a 32-bit processor rejects outright. Wordizing it from the
# verified byte column keeps the bytes provably identical, which is the only
# property the build actually needs from this line.
R3000_ONLY_MNEMONICS = {"rfe"}


def wordize_mips3(line):
    """Rewrite lines the assembler cannot take to .word, using the verified
    byte column: 64-bit mnemonics (data that decoded as MIPS III code) and
    r3000-only opcodes (real code MIPS III dropped)."""
    m = RE_INSN.match(line)
    if m and m.group(3) in MIPS3_DATA_MNEMONICS:
        word = int.from_bytes(bytes.fromhex(m.group(2)), "little")
        return f"{m.group(1)} .word 0x{word:08X}  # data (was: {m.group(3)})"
    if m and m.group(3) in R3000_ONLY_MNEMONICS:
        word = int.from_bytes(bytes.fromhex(m.group(2)), "little")
        return f"{m.group(1)} .word 0x{word:08X}  # r3000-only ({m.group(3)})"
    return line


def parse_800(path=None):
    """Return (lines, funcs, total) where funcs[name] = dict(start_line, end_line,
    start_off, end_off). start_line includes the function's `nonmatching` marker
    if present. Line indices are 0-based and end_line is inclusive."""
    path = path or ASM_DUMP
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


# Every symbol carries its VRAM address as a trailing _XXXXXXXX, so a function
# can be renamed freely as long as the address survives:
#     func_80017850  ->  Swim_CanDive_80017850
# That keeps the whole toolchain address-driven with no symbol map to maintain
# and no way for a name and an address to drift apart. The convention is the one
# FoxdieTeam/mgs_reversing uses. An underscore before the address is required so
# a bare 8-hex-digit word is never mistaken for a symbol.
NAME_ADDR_RE = re.compile(r"_([0-9A-Fa-f]{8})$")


def addr_in_name(name):
    """VRAM address encoded in a symbol name, or None."""
    m = NAME_ADDR_RE.search(name)
    return int(m.group(1), 16) if m else None


def src_files():
    """Every C unit belonging to the SELECTED image ($APE_IMAGE), in a stable
    order.

    src/ has one directory per code image on the disc (src/main for the boot
    EXE, src/bns and src/minigames/ski_kidz_racing..3 for the overlays -- see tools/images.json).
    Scoping to one image is what keeps a MINI3 unit out of the main EXE's build
    once overlay work starts: every unit's address decides where it links, and
    the overlays load at 0x80100000, inside no main-EXE span.

    For the main EXE, loose .c files sitting directly under src/ are also picked
    up: a Mizuchi worktree cut before the per-image split writes there, and its
    match must not silently drop out of the build when the branch lands."""
    img_dir = ROOT / "src" / image_by_key(IMAGE_KEY)["src"].split("/", 1)[1]
    out = list(img_dir.rglob("*.c")) if img_dir.exists() else []
    if IMAGE_KEY == "main":
        out += [p for p in (ROOT / "src").glob("*.c")]
    return sorted(out)


def src_by_addr():
    """VRAM address -> src/**/*.c path, keyed on the address suffix in the
    filename rather than on the filename matching the 800.s symbol. Renaming a
    matched function (func_800975E4.c -> Lamp_CountGlobalMonkeys_800975E4.c)
    must not make it look unmatched to the picker, the grid or psyq-match."""
    out = {}
    for p in src_files():
        a = addr_in_name(p.stem)
        if a is not None:
            out[a] = p
    return out


def addr_of(name):
    a = addr_in_name(name)
    if a is None:
        sys.exit(f"gen-link: cannot derive a VRAM address from name '{name}' — "
                 "every function name must end in _XXXXXXXX (its VRAM address), "
                 "e.g. func_80017850 or Swim_CanDive_80017850")
    return a


# ==============================================================================
# gen-link: split asm + per-function C sections + linker script + map
# ==============================================================================

def split_c_unit(path, out_path, jtbl_size=None):
    """Rewrite C-compiler asm so each function lives in .text.<name>.

    A switch also emits a jump table, and cc1 (both camps) writes it as
    `.rdata / .align 3 / $L12: / .word $L3 ... / .text / $L3: <cases>`. Two
    things have to happen for that to link:

    * the table goes into `.rodata.<fn>`, which gen-link places at the address
      the original table sits at (see _jtbl_extents), and
    * the `.text` that cc1 emits AFTER the table has to route back into
      `.text.<fn>` -- left alone it drops the case bodies into the generic
      `.text`, which link.ld sends to /DISCARD/. The per-section end ASSERT
      catches that loudly, but only because it is still there: never relax an
      ASSERT to make a switch function link.

    Table entries are cc1's own local labels ($L3...), resolved inside this
    object, so nothing here has to fix up their values. .align is dropped for
    the same reason chunks drop it -- the section is placed at an explicit
    address, so alignment can only pad it past its own end.
    """
    lines = path.read_text().splitlines()
    ent_names = set(re.findall(r"^\s*\.ent\s+(\S+)", path.read_text(), re.M))
    forbidden = re.compile(r"^\s*\.(data|sdata|sbss|comm|lcomm)\b")
    out = []
    sectioned = set()
    cur_fn = None          # function whose body we are inside
    in_rodata = False
    rodata_seen = {}       # function -> how many .rdata blocks it has opened
    rodata_body = False
    rodata_bytes = {}      # function -> bytes of table words emitted so far
    for line in lines:
        if forbidden.match(line):
            sys.exit(
                f"gen-link: {path.name} emits data ({line.strip()}). Functions that "
                "produce writable data (e.g. string literals) are not supported by "
                "the link generator yet; read-only switch tables are."
            )
        # maspsx rewrites cc1's `.rdata` as `.section .rodata` (its first
        # switch landed 2026-09-23, mini3 801015A4); both open the table
        if re.match(r"^\s*(\.rdata\b|\.section\s+\.rodata\s*$)", line):
            if cur_fn is None:
                sys.exit(f"gen-link: {path.name} emits .rdata outside a function")
            out.append(f'\t.section .rodata.{cur_fn}, "a"')
            in_rodata = True
            rodata_seen[cur_fn] = rodata_seen.get(cur_fn, 0) + 1
            rodata_body = False
            continue
        if in_rodata:
            if re.match(r"^\s*\.text\b", line):   # back to the case bodies
                out.append(f'\t.section .text.{cur_fn}, "ax"')
                in_rodata = False
                continue
            # the first table's .align is dropped (the section is placed at an
            # explicit address); a later table's `.align 3` becomes an explicit
            # pad word only when the tables so far end off an 8-byte boundary --
            # that reproduces the pad the original left between two tables, while
            # a kept .align would also raise the section's alignment and make gas
            # pad its END (mini1 80117B94: 0x44 bytes of tables grew to 0x48)
            if RE_ALIGN.match(line) and not rodata_body:
                if rodata_seen.get(cur_fn, 0) > 1 and rodata_bytes.get(cur_fn, 0) % 8:
                    out.append("\t.word 0")
                    rodata_bytes[cur_fn] += 4
                continue
            rodata_body = True
            if re.match(r"^\s*\.(word|gpword)\b", line):
                rodata_bytes[cur_fn] = rodata_bytes.get(cur_fn, 0) + 4
            out.append(line)
            continue
        # cc1 emits stray bare `.text` directives between .globl and .ent, so the
        # section switch must go directly before .ent (nothing follows it but code)
        m = re.match(r"^\s*\.ent\s+(\S+)", line)
        if m:
            cur_fn = m.group(1)
            if cur_fn not in sectioned:
                out.append(f'\t.section .text.{cur_fn}, "ax"')
                sectioned.add(cur_fn)
        out.append(line)
    assert sectioned == ent_names, f"missed functions: {ent_names - sectioned}"
    # the zero word _jtbl_extents took along behind several tables (the original
    # section was padded to 8) -- only where the dump really has it
    for fn, n in rodata_bytes.items():
        if rodata_seen.get(fn, 0) > 1 and (jtbl_size or {}).get(fn) == n + 4:
            out += [f'\t.section .rodata.{fn}, "a"', "\t.word 0"]
    out_path.write_text("\n".join(out) + "\n")


def _psyq_relink_module(parts, text_sid, body, values, gp0):
    """Re-apply a module's relocations using the stored link-map values —
    the build-time half of the relink the solver proved byte-exact. Never
    consults the EXE."""
    sections, exports, locals_, imports, relocs = parts

    def term_value(term):
        kind, tid = term
        key = (f"{kind}:{sections[tid][0]}" if tid in sections
               else f"{kind}:{tid}")
        if key in values:
            return values[key]
        if kind == "sym" and f"sym:{imports.get(tid)}" in values:
            return values[f"sym:{imports[tid]}"]
        raise ValueError(f"link map lacks a value for {term}")

    out = bytearray(body)
    for sect, rtype, off, expr in relocs:
        if sect != text_sid:
            continue
        const, terms = _psyq_linearize(expr)
        v = const + sum(term_value(t) * c for t, c in terms.items())
        _psyq_apply(out, rtype, off, v & 0xFFFFFFFF, gp0)
    return bytes(out)


# ---- per-FUNCTION Psy-Q linking (psyq-funcs) ---------------------------------
# A whole-module relink needs the image to lay the module's .text out exactly
# as the SDK object does. Some images carry SDK functions whose MODULE differs
# from every SDK build on hand (another function in it changed size, or the
# neighbours were linked in another order), so the module never relinks while
# the function itself is byte-identical. A function entry takes just that
# function's slice of the object's .text, plus the relocations that fall inside
# it, and places it at the image address. A reference to the module's own
# .text that lands INSIDE the slice resolves against the slice's base; one that
# lands OUTSIDE it (a static neighbour, placed wherever this image put it) is an
# unknown of its own, keyed `text+0xOFF`, solved from the image like an import.

def _psyq_func_relocs(parts, sid, off, size, split=False):
    """The relocations inside .text slice [off, off+size) as
    [(rtype, slice offset, const, {key: coeff})]. Keys are link-map value
    names: `sectbase:.text` (the slice's own module base, = address - off),
    `text+0xOFF` (a .text target outside the slice), `sym:NAME`, and
    `sectbase|sectstart|sectend:<section>` for the other sections. With
    `split`, every distinct target in another section is its own unknown
    (`sectbase:.data+0x2C`): an image whose copy of the module is laid out
    differently has moved its data objects too, so one section base cannot
    serve every reference."""
    sections, exports, locals_, imports, relocs = parts
    out = []
    for sect, rtype, roff, expr in relocs:
        if sect != sid or not off <= roff < off + size:
            continue
        const, terms = _psyq_linearize(expr)
        keyed = {}
        for (kind, tid), c in terms.items():
            if kind == "sym":
                key = f"sym:{imports.get(tid, tid)}"
            elif tid == sid and kind in ("sectbase", "sectstart") and c == 1:
                if not off <= const <= off + size:
                    key, const = f"text+0x{const:X}", 0
                else:
                    key = "sectbase:.text"
            else:
                key = (f"{kind}:{sections[tid][0]}" if tid in sections
                       else f"{kind}:{tid}")
                if split and c == 1:
                    key, const = f"{key}+0x{const & 0xFFFFFFFF:X}", 0
            keyed[key] = keyed.get(key, 0) + c
        out.append((rtype, roff - off, const, keyed))
    return out


def _psyq_func_apply(body, relocs, values, gp0):
    """Re-apply a function slice's relocations from stored values."""
    out = bytearray(body)
    for rtype, roff, const, terms in relocs:
        v = const + sum(values[k] * c for k, c in terms.items())
        _psyq_apply(out, rtype, roff, v & 0xFFFFFFFF, gp0)
    return bytes(out)


def _psyq_func_solve(relocs, body, hit, values, word, half, raw, gp0):
    """Solve a slice's unknowns from the image's reloc sites (the same rules
    as _psyq_try_relink) and prove the relink: re-applying every relocation
    must reproduce the image bytes exactly. Returns the full values dict or
    None."""
    env = dict(values)
    pending = []
    for rtype, roff, const, terms in relocs:
        unknown = [k for k in terms if k not in env]
        if not unknown:
            continue
        if len(unknown) > 1 or terms[unknown[0]] != 1:
            return None
        k = unknown[0]
        others = const + sum(env[t] * c for t, c in terms.items() if t != k)
        site = hit + roff
        if rtype == 16:
            env[k] = (word(site) - others) & 0xFFFFFFFF
        elif rtype == 74:
            v = ((word(site) & 0x03FFFFFF) << 2) | (site & 0xF0000000)
            env[k] = (v - others) & 0xFFFFFFFF
        elif rtype == 100:
            env[k] = (gp0 + half(site) - others) & 0xFFFFFFFF
        else:
            pending.append((rtype, roff, k, others))
    by_key = {}
    for rtype, roff, k, others in pending:
        if k not in env:
            by_key.setdefault((k, others), {}).setdefault(rtype, []).append(roff)
    for (k, others), d in by_key.items():
        if k in env or 82 not in d or 84 not in d:
            continue
        hi = word(hit + d[82][0]) & 0xFFFF
        lo = half(hit + d[84][0])
        env[k] = ((hi << 16) + lo - others) & 0xFFFFFFFF
    if any(k not in env for _r, _o, _c, terms in relocs for k in terms):
        return None
    try:
        out = _psyq_func_apply(body, relocs, env, gp0)
    except ValueError:
        return None
    return env if out == raw(hit, len(body)) else None


def _psyq_carveouts(funcs, c_extents, libdir, gp0):
    """Every relink-proven module in tools/psyq_link.json becomes a carve at
    its exact address extent [base, base+size). The build drops these ranges
    from 800_split.s by ADDRESS (see cmd_gen_link), so the disassembler's
    glabel/dlabel boundaries are irrelevant — a module may cover a partial
    span or straddle a data-as-code label. A module overlapping a C-matched
    function is skipped (C wins). Returns [(start, end, key, words, labels)]
    with labels = [(offset, symbol, is_global)] for every disassembled
    function start and SDK symbol inside the extent."""
    link_map = json.loads(PSYQ_LINK.read_text())
    link_map.pop("__gp0__", None)
    by_key = {}
    for lib, mod, parts, sid, body, mask, syms in _psyq_modules(libdir):
        by_key.setdefault((lib, mod, len(body)), (parts, sid, body, syms))
    addr_to_name = {vram_of(f["start_off"]): n for n, f in funcs.items()}
    func_addrs = sorted(addr_to_name)
    items, seen, skipped = [], set(), []
    for base_s, entry in sorted(link_map.items()):
        base = int(base_s, 16)
        end = base + entry["size"]
        if (base, end) in seen:
            continue                 # byte-identical object shipped in two libs
        fn = entry.get("function")     # per-function entry (psyq-funcs)
        key = (entry["lib"], entry["module"],
               fn["module_size"] if fn else entry["size"])
        if key not in by_key:
            skipped.append((entry["lib"], entry["module"], "not in SDK libs"))
            continue
        if any(cs < end and ce > base for cs, ce in c_extents):
            skipped.append((entry["lib"], entry["module"], "overlaps C match"))
            continue
        seen.add((base, end))
        parts, sid, body, syms = by_key[key]
        if fn:
            o = fn["offset"]
            words = _psyq_func_apply(
                body[o:o + entry["size"]],
                _psyq_func_relocs(parts, sid, o, entry["size"],
                                  fn.get("split", False)),
                entry["values"], entry.get("gp0", gp0))
            syms = [(so - o, nm) for so, nm in syms
                    if o <= so < o + entry["size"]]
        else:
            words = _psyq_relink_module(parts, sid, body, entry["values"], gp0)
        labels = [(0, f"psyq_{base:08X}", False)]
        lo = bisect.bisect_left(func_addrs, base)
        for a in func_addrs[lo:]:            # func_ labels callers link to
            if a >= end:
                break
            labels.append((a - base, addr_to_name[a], True))
        for off, nm in syms:                 # real SDK names as aliases
            if off < len(words) and not any(nm == l[1] for l in labels):
                labels.append((off, nm, True))
        items.append((base, end, f"psyq_{base:08X}", words, labels))
    if skipped:
        print(f"gen-link: {len(skipped)} Psy-Q modules stay asm: "
              + "; ".join(f"{l}:{m} ({w})" for l, m, w in skipped[:6])
              + (" …" if len(skipped) > 6 else ""))
    return items


def _emit_overlay_header(gen_dir):
    """Write the selected overlay's 0x800-byte PS-EXE header as asm.

    asm/header.s is hand-written for the main EXE, with every field commented.
    An overlay's header is emitted verbatim from the original bytes instead:
    nothing in the build needs to vary those fields, and copying words is both
    simpler and impossible to get subtly wrong (a mistyped .text size would
    only show up as a link-time ASSERT much later)."""
    img = image_by_key(IMAGE_KEY)
    head = (ROOT / "orig" / img["file"]).read_bytes()[:FILE_BASE]
    # a carved BNS module is header-less (FILE_BASE 0): the file starts at the
    # load address, so there is nothing to copy and the unit is empty

    out = [f"/* {img['file']} PS-EXE header, copied verbatim from the original",
           "   (generated by ape.py gen-link -- do not edit) */",
           ".section .data", ""]
    for i in range(0, FILE_BASE, 4):
        out.append(f".word 0x{struct.unpack_from('<I', head, i)[0]:08X}")
    (gen_dir / "header.s").write_text("\n".join(out) + "\n")


def _classify_c_source(path, text, legacy):
    """Allow plain C and exact, documented pre-existing assembly exceptions."""
    stripped = re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
                      ' ', text.replace('\\\n', ''), flags=re.S)
    if not re.search(r"\b(?:asm|__asm|__asm__)\s*\(", stripped):
        return "plain"
    entry = legacy.get(path)
    if (entry and entry.get("reason")
            and hashlib.sha256(text.encode()).hexdigest() == entry.get("sha256")):
        return "legacy"
    sys.exit(f"check-c: {path} contains new or changed explicit assembly/register bindings; "
             "write plain C, or leave this function unmatched and record the blocker")


def check_c_sources(paths):
    legacy = json.loads((ROOT / "tools" / "legacy_asm.json").read_text())
    counts = {"plain": 0, "legacy": 0}
    for path in paths:
        kind = _classify_c_source(str(path.relative_to(ROOT)), path.read_text(), legacy)
        counts[kind] += 1
    return counts


def cmd_check_c(args):
    paths = sorted((ROOT / "src").rglob("*.c")) if args.all_images else src_files()
    counts = check_c_sources(paths)
    print(f"check-c: {counts['plain']} sources without explicit asm; "
          f"{counts['legacy']} frozen assembly-assisted sources (tools/legacy_asm.json)")


def cmd_gen_link(args):
    check_c_sources(src_files())
    gen_dir = BUILD / "gen"
    gen_dir.mkdir(parents=True, exist_ok=True)
    if IMAGE_KEY != "main":
        _emit_overlay_header(gen_dir)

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
            sys.exit(f"gen-link: {n} is defined in C but not found in "
                     f"{ASM_DUMP.relative_to(ROOT)}")
        span_group.setdefault(owner, []).append(n)
    for owner, group in span_group.items():
        group.sort(key=addr_of)
        f = funcs[owner]
        if addr_of(group[0]) != vram_of(f["start_off"]):
            sys.exit(
                f"gen-link: C defines {group} inside asm function {owner} but not its "
                f"start 0x{vram_of(f['start_off']):08X}; the whole merged group must be decompiled together"
            )

    # ---- Psy-Q modules: SDK objects relinked via tools/psyq_link.json ----
    psyq_items = []
    if PSYQ_LINK.exists():
        libdir = Path(os.environ.get(
            "PSYQ_LIBS", str(Path.home() / "ape-tools" / "psyq" / "v45" / "LIB"))).expanduser()
        if libdir.is_dir():
            link_map_gp0 = json.loads(PSYQ_LINK.read_text()).get("__gp0__", 0)
            c_extents = [(vram_of(funcs[n]["start_off"]),
                          vram_of(funcs[n]["end_off"])) for n in span_group]
            psyq_items = _psyq_carveouts(funcs, c_extents, libdir, link_map_gp0)
        else:
            print(f"gen-link: {libdir} missing — lib region stays asm "
                  "(set PSYQ_LIBS; see docs/psyq.md)")

    # ---- write 800_split.s: drop C-matched bodies (whole spans) and Psy-Q
    # module bytes (by address, so a module can cover a partial span or
    # straddle a data label), inserting a chunk section wherever asm resumes.
    psyq_cuts = sorted((s, e) for s, e, _, _, _ in psyq_items)
    cut_starts = [s for s, _ in psyq_cuts]

    def in_psyq(addr):
        i = bisect.bisect_right(cut_starts, addr) - 1
        return i >= 0 and psyq_cuts[i][0] <= addr < psyq_cuts[i][1]

    # per-line reference address: a label naming func_XXXXXXXX resolves to that
    # function's address (so its endlabel/nonmatching drop with it, wherever
    # they physically sit); otherwise the line's own byte offset
    line_vram, off = [], FILE_BASE
    for line in lines:
        line_vram.append(vram_of(off))
        off += line_size(line)
    # Any label directive, whatever the symbol's prefix. spimdisasm emits
    # func_ / D_ / jtbl_ / T_ depending on what it thinks it found, and the
    # address is what matters -- so this keys on the project-wide rule that
    # every symbol ends in _XXXXXXXX (addr_in_name), not on a prefix list.
    # A whitelist here used to silently miss T_ and jtbl_ labels, which meant
    # the `.size` guard below never fired for them.
    RE_LABEL_DIR = re.compile(
        r"^(?:glabel|endlabel|enddlabel|dlabel|alabel|nonmatching)\s+"
        r"([A-Za-z_.][\w.$]*)")

    RE_JTBL_ENTRY = re.compile(
        r"\s*(?:/\*.*?\*/)?\s*\.word\s+0x([0-9A-Fa-f]{8})\s*$")

    def label_addr(line):
        """VRAM address named by a label directive, or None."""
        m = RE_LABEL_DIR.match(line)
        return addr_in_name(m.group(1)) if m else None

    # ---- switch jump tables owned by C-matched functions ----
    # A matched switch supplies its own table from .rodata.<fn>, so the copy in
    # the asm dump has to come out and the section has to land exactly where it
    # was. The owning function is found from the asm: its span still references
    # jtbl_XXXXXXXX in asm/800.s even though the span is dropped from the split
    # output. A table runs from its dlabel to the next label directive.
    jtbl_ranges = []                  # (start, end, owning C function)
    label_line = {}
    for j, ln in enumerate(lines):
        m = RE_LABEL_DIR.match(ln)
        if m and ln.startswith("dlabel"):
            a = addr_in_name(m.group(1))
            if a is not None:
                label_line[a] = j
    for owner, group in span_group.items():
        f = funcs[owner]
        body = lines[f["start_line"]:f["end_line"] + 1]
        for taddr in sorted({int(h, 16) for h in
                             re.findall(r"\bjtbl_([0-9A-Fa-f]{8})\b", "\n".join(body))}):
            j = label_line.get(taddr)
            if j is None:
                sys.exit(f"gen-link: {owner} references jtbl_{taddr:08X} but "
                         f"{ASM_DUMP.name} has no dlabel for it")
            # the owner is the group member whose code REFERENCES the table
            # (the table's own address, in .rodata, is past every function)
            ref = next(line_vram[f["start_line"] + k] for k, ln in enumerate(body)
                       if f"jtbl_{taddr:08X}" in ln.upper().replace("JTBL_", "jtbl_"))
            owns = [n for n in group if addr_of(n) <= ref]
            ofn = owns[-1] if owns else group[0]
            # Where the table ENDS the disassembler can only guess: it runs the
            # dlabel to the next label directive, which sweeps up whatever the
            # original `.align 3` left behind (a zero word) and, where no label
            # intervenes, the data after it. cc1 emits one word per case and
            # every one of them is a branch target inside the owning function,
            # so the table stops at the first word that is not. What is swept up
            # stays in the asm dump, where the build proves it byte for byte --
            # this only ever TIGHTENS the extent, never the ASSERT below it.
            lo, hi = vram_of(f["start_off"]), vram_of(f["end_off"])
            # A function with several switches emits its tables back to back,
            # each behind its own `.align 3`: the walk steps over that zero pad
            # word and over the label of a following table (spimdisasm may call
            # it D_ rather than jtbl_) as long as the words after them are still
            # this function's case targets, so one .rodata.<fn> covers them all.
            end, label_seen, tables = taddr, False, 1
            for k in range(j + 1, len(lines)):
                sz = line_size(lines[k])
                if not sz:
                    label_seen |= lines[k].startswith("dlabel")
                    continue
                w = RE_JTBL_ENTRY.match(lines[k])
                if sz == 4 and w and int(w.group(1), 16) == 0:
                    continue
                if sz != 4 or not w or not (lo <= int(w.group(1), 16) < hi):
                    break
                end = line_vram[k] + sz
                tables += label_seen
                label_seen = False
            # split_c_unit drops the first `.align 3` but keeps the later ones,
            # so a section holding two or more tables is 8-aligned and GNU as
            # pads its size to 8: a tail ending 4 bytes short of that takes the
            # zero word behind it along (bns.00E000 func_8013B6E4: 5 + pad + 5
            # entries, 0x30 bytes to 0x8013C558). A single table's section stays
            # 4-aligned and unpadded (main func_80054C7C, 124 bytes).
            if end % 8 and tables > 1:
                pad = next((k for k in range(j + 1, len(lines))
                            if line_vram[k] == end and line_size(lines[k]) == 4), None)
                w = RE_JTBL_ENTRY.match(lines[pad]) if pad is not None else None
                if w and int(w.group(1), 16) == 0:
                    end += 4
            if any(fn == ofn and s <= taddr < e for s, e, fn in jtbl_ranges):
                continue              # a later table already covered above
            jtbl_ranges.append((taddr, end, ofn))
    seen_t = {}
    for st, _, fn in jtbl_ranges:
        if st in seen_t:
            sys.exit(f"gen-link: jtbl_{st:08X} claimed by both {seen_t[st]} and {fn}")
        seen_t[st] = fn
    if jtbl_ranges:
        # fold into the address-based drop list the emission loop already uses
        psyq_cuts = sorted(psyq_cuts + [(s, e) for s, e, _ in jtbl_ranges])
        cut_starts = [s for s, _ in psyq_cuts]

    def psyq_dropped(i):
        laddr = label_addr(lines[i])
        if laddr is not None:
            if in_psyq(laddr):
                return True
            # an endlabel/enddlabel emits `.size label, . - label`; if a cut
            # falls between the label and here the subtraction spans a section
            # boundary and won't evaluate. .size is ELF metadata the linker
            # discards, so dropping it changes no output byte.
            if lines[i].startswith(("endlabel", "enddlabel")) and \
                    any(s < line_vram[i] and e > laddr for s, e in psyq_cuts):
                return True
            return False
        if line_size(lines[i]) > 0:
            return in_psyq(line_vram[i])
        return False                 # blanks / directives: kept, harmless

    drop_by_start = {funcs[n]["start_line"]:
                     (funcs[n]["end_line"], vram_of(funcs[n]["end_off"]))
                     for n in span_group}
    out = []
    pending_section = None            # a chunk must be opened before next asm
    i = 0
    while i < len(lines):
        if i in drop_by_start:                       # C-matched: drop the span
            end_line, restart = drop_by_start[i]
            pending_section = restart
            i = end_line + 1
            continue
        if psyq_dropped(i):                          # Psy-Q: drop by address
            if line_size(lines[i]) > 0:
                pending_section = line_vram[i]        # bytes removed → reopen
            i += 1                                    # a chunk when asm resumes
            continue
        line = lines[i]
        if RE_ALIGN.match(line):
            # spimdisasm emits `.align 4` (GNU as: 2**4 = SIXTEEN bytes) at the
            # top of its dumps; asm/800.s has none. Every chunk is placed at an
            # explicit address by the linker script, so section alignment can
            # only pad a chunk past its own end and overlap the next one --
            # which is exactly what MINI1 did, its first chunk ending at
            # 0x801237D8 (8 mod 16). Dropping it emits no bytes; the per-chunk
            # ASSERTs and the final byte compare prove that.
            i += 1
            continue
        if RE_SECTION_TEXT.match(line):
            out.append(f'.section .text.chunk_{VRAM_BASE:08X}, "ax"')
        elif pending_section is not None and line.strip() != "":
            la = label_addr(line)
            addr = la if la is not None else line_vram[i]
            out.append(f'.section .text.chunk_{addr:08X}, "ax"')
            pending_section = None
            out.append(wordize_mips3(line))
        else:
            out.append(wordize_mips3(line))
        i += 1
    (gen_dir / "800_split.s").write_text("\n".join(out) + "\n")

    # ---- write per-unit split asm ----
    for p in units:
        split_c_unit(p, gen_dir / (p.name.replace(".mas.s", "") + "_split.s"),
                     {fn: e - st for st, e, fn in jtbl_ranges})

    # ---- write psyq_split.s: relinked SDK module words + labels ----
    if psyq_items:
        seen_labels = set()
        ps = []
        for start, end, key, words, labels in psyq_items:
            ps.append(f'.section .text.{key}, "ax"')
            by_off = {}
            for off, nm, is_global in labels:
                if nm in seen_labels:
                    continue
                seen_labels.add(nm)
                by_off.setdefault(off, []).append((nm, is_global))
            for i in range(0, len(words), 4):
                for nm, is_global in by_off.get(i, ()):
                    if is_global:
                        ps.append(f".globl {nm}")
                    ps.append(f"{nm}:")
                w = struct.unpack_from("<I", words, i)[0]
                ps.append(f".word 0x{w:08X}")
        (gen_dir / "psyq_split.s").write_text("\n".join(ps) + "\n")
    else:
        (gen_dir / "psyq_split.s").unlink(missing_ok=True)

    # ---- build ordered item list: chunks + matched funcs + SDK modules ----
    carve = []
    for owner in span_group:
        f = funcs[owner]
        carve.append((vram_of(f["start_off"]), vram_of(f["end_off"]), "c", owner))
    for start, end, key, words, labels in psyq_items:
        carve.append((start, end, "psyq", key))
    for start, end, fn in jtbl_ranges:
        carve.append((start, end, "rodata", fn))
    carve.sort()
    items = []
    pos = VRAM_BASE
    for start, end, kind, payload in carve:
        if start < pos:
            sys.exit(f"gen-link: overlapping carveouts at 0x{start:08X}")
        if start > pos:
            items.append(("chunk", pos, start, None))
        if kind == "c":
            group = span_group[payload]
            for j, n in enumerate(group):
                s = addr_of(n)
                e = addr_of(group[j + 1]) if j + 1 < len(group) else end
                items.append(("cfunc", s, e, n))
        elif kind == "rodata":
            items.append(("rodata", start, end, payload))
        else:
            items.append(("psyq", start, end, payload))
        pos = end
    end_vram = vram_of(FILE_BASE + total)
    if pos < end_vram:
        items.append(("chunk", pos, end_vram, None))

    # ---- linker script ----
    ld = ["OUTPUT_ARCH(mips)"]
    gp = image_gp()
    if gp is not None:
        # every %gp_rel in a C unit resolves against this (S + A - _gp), and
        # ld will not guess it for a script without .sdata
        ld.append(f"_gp = 0x{gp:08X};")
    ld += [
        f"INCLUDE {BUILD_REL}/gen/undefined.ld",
        "SECTIONS",
        "{",
        f"    . = 0x{VRAM_BASE - FILE_BASE:08X};",
        f"    .header : {{ {BUILD_REL}/obj/header.o(.data) }}",
        f'    ASSERT(. == 0x{VRAM_BASE:08X}, "header must be exactly 0x{FILE_BASE:X} bytes")',
    ]
    for kind, start, end, name in items:
        if kind == "chunk":
            sec, src = f".text.chunk_{start:08X}", f"{BUILD_REL}/obj/800_split.o"
            label = f"chunk_{start:08X}"
        elif kind == "psyq":
            sec, src = f".text.{name}", f"{BUILD_REL}/obj/psyq_split.o"
            label = name
        elif kind == "rodata":
            # the switch table of a matched function, placed where the asm dump
            # had it; the ASSERT below is what proves the compiler produced the
            # same table, so it must never be relaxed to make a switch link
            sec, src = f".rodata.{name}", f"{BUILD_REL}/obj/{matched[name]}.o"
            label = f"jtbl of {name}"
        else:
            sec, src = f".text.{name}", f"{BUILD_REL}/obj/{matched[name]}.o"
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
    psyq_meta = {f"psyq_{int(a, 16):08X}": v for a, v in
                 json.loads(PSYQ_LINK.read_text()).items()
                 if a != "__gp0__"} if psyq_items else {}
    for kind, start, end, name in items:
        # a switch table shares its function's name, so key it by address or it
        # would overwrite the function's own map entry
        key = (f"jtbl_{start:08X}" if kind == "rodata"
               else name if name else f"chunk_{start:08X}")
        if kind == "psyq":
            m = psyq_meta.get(name, {})
            source = f"Psy-Q 4.5 ({m.get('lib', '?')}:{m.get('module', '?')})"
            if m.get("function"):
                source += f" function {m['function']['name']}"
        elif kind == "cfunc":
            source = f"src ({matched[name]}.c)"
        elif kind == "rodata":
            source = f"src ({matched[name]}.c switch table)"
        else:
            source = str(ASM_DUMP.relative_to(ROOT))
        mapping[key] = {
            "vram": start,
            "offset": start - VRAM_BASE + FILE_BASE,
            "size": end - start,
            "source": source,
        }
    (gen_dir / "map.json").write_text(json.dumps(mapping, indent=1))

    print(f"gen-link: {len(matched)} C functions, {len(psyq_items)} Psy-Q SDK modules, "
          f"{sum(1 for i in items if i[0] == 'chunk')} asm chunks, "
          f"image 0x{total:X} bytes")


# ==============================================================================
# gen-undefined: synthesize address-named symbols the image never defines
# ==============================================================================
# The dump references addresses outside the EXE (hardware registers, overlay
# RAM, junk jal targets inside data-as-code) plus a few unlabeled interior
# addresses. Their names encode their addresses, so defining each at its own
# address reproduces the original bytes exactly. Reads `nm` output for ALL
# objects (a symbol undefined in one object may be defined in another).

# Synthetic labels for SDK internals that have no symbol of their own (LIBGPU_SYS_23C4: library, module, offset).
_SDK_SYNTHETIC = re.compile(r"^LIB[A-Z0-9]+_[A-Z0-9]+_[0-9A-F]+$")


def _sdk_symbol_addrs():
    """Real Psy-Q symbol name -> address for the SDK functions linked into the selected image (its
    psyq_names file; main's for a BNS module, which calls into the main EXE). Synthetic labels and names
    found at more than one address are left out. Lets C call SDK functions by their own names
    (experiments/runtime/sdk_names.py) while undefined symbols stay resolvable."""
    files = [ROOT / "tools" / "psyq_names.json"] if IMAGE_KEY.startswith("bns") else [PSYQ_NAMES]
    seen = {}
    for f in files:
        if not f.exists():
            continue
        for a, v in json.loads(f.read_text()).items():
            name = v.get("name") if isinstance(v, dict) else None
            if not name or _SDK_SYNTHETIC.match(name):
                continue
            addr = int(a, 16)
            if IMAGE_KEY.startswith("bns") and addr >= 0x80100000:
                continue
            seen.setdefault(name, set()).add(addr)
    return {n: next(iter(a)) for n, a in seen.items() if len(a) == 1}


def _gen_undefined_text(nm_output, lo=None, hi=None):
    """Linker defs for every address-named symbol the objects reference but do
    not define. Shared by gen-link's build step and `disasm --verify`; lo/hi
    bound the "unlabeled interior address" count only (it is a diagnostic --
    the name encodes the address correctly either way)."""
    lo = VRAM_BASE if lo is None else lo
    hi = IMAGE_END if hi is None else hi
    undefined, defined = set(), set()
    for line in nm_output.splitlines():
        parts = line.split()
        if len(parts) < 2:
            continue
        kind, name = parts[-2], parts[-1]
        (undefined if kind == "U" else defined).add(name)

    bad, defs, inside = [], {}, 0
    sdk = _sdk_symbol_addrs()
    for name in undefined - defined:
        m = re.search(r"_([0-9A-Fa-f]{8})(?:_[A-Za-z]\w*)?$", name)
        if not m and name in sdk:
            defs[name] = sdk[name]  # a Psy-Q SDK function called by its real name
            continue
        if not m:
            bad.append(f"{name}: no address in name; cannot synthesize")
            continue
        addr = int(m.group(1), 16)
        if lo <= addr < hi:
            inside += 1  # unlabeled interior address; name still encodes it correctly
        defs[name] = addr

    if bad:
        for b in sorted(set(bad)):
            print(f"gen-undefined: {b}", file=sys.stderr)
        sys.exit(1)

    out = ["/* auto-generated: address-named symbols with no definition in the dump */"]
    out += [f"{name} = 0x{defs[name]:08X};" for name in sorted(defs)]
    print(f"gen-undefined: synthesized {len(defs)} symbols "
          f"({inside} unlabeled in-image addresses)", file=sys.stderr)
    return "\n".join(out) + "\n"


def cmd_gen_undefined(_args):
    sys.stdout.write(_gen_undefined_text(sys.stdin.read()))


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


# Scratchpad addresses (0x1F800000-0x1F8003FF) that spimdisasm gave a D_ symbol.
# Folding them back to plain immediates is what keeps a byte-identical C function
# from being scored as a miss -- see _fold_scratchpad_syms.
RE_SCRATCHPAD_REL = re.compile(r"%(hi|lo)\(D_(1F8[0-9A-Fa-f]{5})\)")


def _fold_scratchpad_syms(line):
    """Render %hi/%lo of a SCRATCHPAD D_ symbol as the immediate it assembles to.

    spimdisasm names every referenced address, including ones in the PS1's 1 KB
    scratchpad at 0x1F800000, so a pointer bump of 4 disassembles as
    `addiu $a3, $a3, %lo(D_1F800004)`. Assembling that emits a RELOCATION; the
    same C (`p++` on a scratchpad pointer) emits a plain immediate. Identical
    words after linking -- `0400E724` either way, and build.sh MATCHes -- but
    objdiff compares OBJECTS, so it reported an argument mismatch and the batch
    threw the function away as a failure.

    That cost three functions in one 12-pick batch on 2026-09-08, each already
    byte-identical: func_80017E7C, func_80017CF4 and func_80051AC4 were scored
    1, 1 and 2 instructions off, landed unchanged by hand, and hashed clean.
    31 functions in the main EXE and 72 disc-wide carry the rendering.

    Safe because the scratchpad is fixed hardware, never relocated: the address
    is absolute and known at disassembly time, so the immediate IS the answer.
    In-image D_800xxxxx symbols are left alone -- there the relocation is real,
    and compiled C emits %hi/%lo against the same symbol."""
    def sub(m):
        v = int(m.group(2), 16)
        return f"0x{(v + 0x8000) >> 16:X}" if m.group(1) == "hi" else f"0x{v & 0xFFFF:X}"
    return RE_SCRATCHPAD_REL.sub(sub, line)


RE_JTBL_REF = re.compile(r"\bjtbl_([0-9A-Fa-f]{8})\b")
_JTBL_CACHE = {}


def _jtbl_tables(lines):
    """index of `dlabel jtbl_XXXXXXXX` -> its .word entries, built once per dump."""
    key = id(lines)
    if key not in _JTBL_CACHE:
        tables, cur = {}, None
        for l in lines:
            m = re.match(r"dlabel (jtbl_[0-9A-Fa-f]{8})\s*$", l)
            if m:
                cur = tables.setdefault(m.group(1), [])
                continue
            if cur is not None:
                w = re.search(r"\.word (0x[0-9A-Fa-f]+)", l)
                if w:
                    cur.append(int(w.group(1), 16))
                elif l.strip():
                    cur = None
        _JTBL_CACHE.clear()
        _JTBL_CACHE[key] = tables
    return _JTBL_CACHE[key]


def _jtbl_comment(lines, body):
    """Spell out any switch jump table the function reaches, as a trailing comment.

    The body only ever REFERENCES its table -- `lui $v0, %hi(jtbl_800A5C80)` --
    while the words themselves sit far away in .rodata, so nothing the matcher
    is shown says which cases exist or where they land. It was left to guess,
    and guessed structurally wrong: func_800689CC's real table is 12 entries
    with cases 0/4 and 2/5 sharing a target, against which the model invented
    eight consecutive cases and no default at all. objdiff cannot correct that
    either -- the table is .rodata, and objdiff compares .text -- so the run
    scored it "2 differences" (both of them the cosmetic [.rodata]-vs-jtbl_
    symbol rendering) while the actual defect, the table contents, went
    unmentioned. build.sh caught it: FAIL jtbl_800A5C80.

    Jump-table functions ARE matchable once the mapping is visible --
    func_8005BBB8 matched with a 16-entry table, its default: arm included --
    and 151 of the 1,175 eligible functions disc-wide (77 in the main EXE)
    reach one. A comment is inert: these dumps get reassembled into the target
    objects, so the table must not become data the assembler emits here.

    Entries are printed as `case N -> 800689FC`, with the address rendered bare
    so it lines up with the labels already in the body above."""
    names = []
    for l in body:
        for m in RE_JTBL_REF.finditer(l):
            n = "jtbl_" + m.group(1).upper()
            if n not in names:
                names.append(n)
    if not names:
        return ""
    tables = _jtbl_tables(lines)
    out = []
    for n in names:
        words = tables.get(n)
        if not words:
            continue
        out.append(f"/* {n}: {len(words)} entries -- the switch's case -> target map.")
        out.append(" * Any case index not listed below is the default arm.")
        for i, w in enumerate(words):
            out.append(f" *   case {i} -> {w:08X}")
        out.append(" */")
    return "\n".join(out) + "\n" if out else ""


def func_asm_text(lines, f):
    # wordize_mips3 for the same reason gen-link applies it to 800_split.s:
    # these dumps are reassembled into the target objects objdiff compares
    # against, so a line the pinned assembler cannot take (MIPS III data-as-
    # code, or the one r3000-only `rfe`) fails the whole image's prep rather
    # than just that function.
    body = [_fold_scratchpad_syms(wordize_mips3(l))
            for l in lines[f["start_line"] : f["end_line"] + 1]]
    while body and not body[0].startswith("glabel"):  # drop nonmatching marker
        body.pop(0)
    return FUNC_HEADER + "\n".join(body) + "\n" + _jtbl_comment(lines, body)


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
        have = src_by_addr()
        names = sorted(n for n in funcs if addr_in_name(n) not in have)

    outdir = Path(args.outdir) if args.outdir else funcs_asm_dir()
    outdir.mkdir(parents=True, exist_ok=True)
    for n in names:
        (outdir / f"{n}.s").write_text(func_asm_text(lines, funcs[n]))
    print(f"wrote {len(names)} files to {outdir}")


# ==============================================================================
# cc-config: which compiler built a given function
# ==============================================================================
# Existing compiler pipelines:
#   2.7.2 -O2 -G8  maspsx --aspsx-version=2.79 | as
#   2.8.1 -O2 -G0  expand-macros | as
# Explicit, audited assignments take precedence over everything else. Below
# them, the default is GCC 2.8.1 except in MIXED_CAMP_IMAGES, which keep the
# target-asm heuristic.
#
# The heuristic defaulted to 2.7.2 whenever no 2.8.1 fingerprint fired, and a
# function too small to touch a global or spill a register has none. Measured
# 2026-09-15 by recompiling every matched unit it routed to 2.7.2 with 2.8.1:
# 273 of 312 still matched byte-for-byte, so small leaf functions come out of
# both compilers identically. Only 26 need 2.7.2: 15 in mini3 and 6 in
# bns.0CF000 (both kept on the heuristic), plus 5 strays with explicit
# assignments (three in main, two LIBMCX functions in bns.00E000). Everywhere
# else 2.8.1 already built 2,452 of 2,478 matched units. The old default sent
# ~140 of the smallest open functions to the wrong compiler, the picker's first
# choices.

CC_CONFIG = {                       # camp -> (compiler dir suffix, cc1 flags)
    "split": ("2.8.1", "-O2 -G0"),
    "macro": ("2.7.2", "-O2 -G8"),
    # gp-relative small data. The minigame overlays were linked in the main
    # EXE's link (their headers carry gp0 = 0 and their entry code never sets
    # $gp), so their scalar globals live in the shared .sbss and every access
    # is `lw/sw x, off($gp)`: 82 of mini1's 141 open functions (84% of its
    # instructions) and 87 of mini2's 175 (67%) -- and not one matched
    # function anywhere, because -G0 can never emit them (2026-09-16). cc1
    # -G8 emits `.extern sym, size` for scalars up to 8 bytes and the
    # ASSEMBLER (also -G8, see _as_flags_for) turns their accesses into
    # %gp_rel; link.ld defines _gp per image (images.json "gp"). The unit
    # names each variable by its absolute address (gp + offset), so
    # gen-undefined defines it and ld resolves the offset.
    "gp": ("2.8.1", "-O2 -G8"),
    # first scheduling pass off. Not a compiler camp: 1,923 of the 2,886
    # matched 2.8.1 units NEED sched1 (audited 2026-09-16), but a handful only
    # reproduce without it (our sched1 hoists a load above two stores that
    # the original left in place). Pinned per function in
    # compiler_assignments.json, never routed by heuristic.
    "nosched1": ("2.8.1", "-O2 -G0 -fno-schedule-insns"),
    # gp unit with split addresses off: a non-small global's `lui`/`%lo` pair
    # stays one assembler macro, so cc1's delay-slot filler cannot hoist the
    # `lui` half into the preceding branch's slot (mini1:8010ED98 wants that
    # slot empty; the same source under "gp" fills it). Neither 2.7.2 nor a
    # scheduling flag reproduces it. Pinned per function, never routed.
    "gp-nosplit": ("2.8.1", "-O2 -G8 -mno-split-addresses"),
    # loop-invariant hoisting threshold. loop.c moves a single-use invariant
    # (a `slti`, a `li 2`, the `lui` half of an address, `addiu sN,sp,off`)
    # out of a loop only when threshold * savings * lifetime >= the loop's
    # insn count, and threshold is (has_call ? 1 : 2) * (1 + n_non_fixed_regs).
    # Our cc1 defaults to soft float, which marks the 32 FP registers fixed;
    # -mhard-float un-fixes them and so roughly doubles the threshold. It has
    # no other effect on integer-only code (3,005 of the 3,047 matched 2.8.1
    # units compile to the same cc1 output either way, audited 2026-09-21).
    # The original hoists in these functions where our default leaves the
    # invariant inside, but NOT everywhere: 42 matched units (37 of them in
    # mini1/mini2) only reproduce with the lower threshold, and sweeping the
    # register count with -ffixed-$fN found no single value that satisfies
    # both sets, so this is a per-function pin, never a default and never
    # routed. Nine functions landed on it the day it was found, seven of them
    # drafts that had been abandoned as near-misses (main's sound library).
    "hoist": ("2.8.1", "-O2 -G0 -mhard-float"),
    # the same split-addresses-off shape outside gp code: mini3's 2.8.1 units
    # (80108764, 80109C1C, 80109CB4 -- the last two twins) keep each global's
    # `lui`/`%lo` pair together where "split" schedules the halves apart.
    # Pinned per function, never routed (2026-09-22).
    "nosplit": ("2.8.1", "-O2 -G0 -mno-split-addresses"),
    # the hoist pin on the macro camp: 2.7.2 -O2 -G8 with -mhard-float, whose
    # loop.c threshold works the same way. mini3's libcd copy (CdControl,
    # CdControlF, CdControlB at 8010DFDC/8010E118/8010E24C -- the retry loop's
    # invariants) matches only this way, and under GNU as rather than maspsx:
    # tryx camp 272+gas+g8+hoist. Their twins in main, mini1 and mini2 are
    # linked from the SDK's own LIBCD objects. Pinned per function, never
    # routed (2026-09-23).
    "macro-hoist": ("2.7.2", "-O2 -G8 -mhard-float"),
}
MIXED_CAMP_IMAGES = {"mini3", "bns.0CF000"}
# Optional per-function pipeline pins in compiler_assignments.json, beside
# compiler/flags/assembler. Each reproduces something a whole camp cannot,
# because turning it on globally breaks functions already matched without it:
#   sink_restores: true   cc1 output goes through `ape.py sink-restores` first:
#                         the callee-saved restores sink back down to the stack
#                         pop (mini3 keeps them grouped where our sched2
#                         interleaves them; global, it breaks 7 of 60 mini3 units)
#   expand_div: true      maspsx gets --expand-div: the ASPSX div macro WITH
#                         its divide-by-zero trap and the nop after mflo (maspsx
#                         families only; main's originals never carry that nop,
#                         mini3's 80104410 does)
#   assembler_g: "-G0"    the assembler's -G, overriding the rule that a 2.8.1
#                         -G8 unit assembles -G8: cc1 -G8 shapes the code (its
#                         small-data decisions) but every access stays a full
#                         lui/%lo pair (mini3 801015A4). Also drops maspsx's
#                         --dont-force-G0, which only a -G8 assembler wants.
# `cc-config --assembler` prints the two flags as trailing words
# (`sink-restores`, `expand-div`) after the family and -G; build.sh and
# mizuchi.yaml apply them. Added 2026-09-23.
ASSIGNMENT_OPTIONS = ("sink_restores", "expand_div", "assembler_g")
# cc1 flags an assignment may add to any CC_CONFIG camp's flags. The pinned
# flags must be a camp's flags plus (at the end) a subset of these.
#   -fno-delayed-branch   no reorg: every branch delay slot is left to the
#                         assembler, which is what some mini3 targets show
#                         (GNU as swaps in the insn above, or pads a nop). It
#                         also costs reorg's epilogue fill, which the targets
#                         do have, so such a unit runs through `ape.py
#                         dbr-epilogue` (cc-config --assembler prints
#                         `dbr-epilogue`). mini3 80114418, 2026-09-24.
PIN_CC1_FLAGS = ("-fno-delayed-branch",)
# cc1 flags a pin under an ORIGINAL PsyQ compiler (psyq4.x, see
# PINNED_COMPILERS) may add as well, after the camp's flags:
#   -mmips-as             CC1PSX's MIPS-assembler output mode: `la`/`lw sym`
#                         stay one unsplit assembler macro (what 2.8.1's
#                         -mno-split-addresses gives; CC1PSX 4.1 rejects that
#                         flag). mini3's libcd/libpad SDK code was compiled
#                         this way: mini3 8011295C is byte-identical only as
#                         psyq4.1 -O2 -G0 -mmips-as + gas. 2026-09-24.
PSYQ_PIN_CC1_FLAGS = ("-mmips-as",)
# `assembler` values an assignment may pin. The -ep families run cc1's output
# through `reorder-epilogue` first (the frame-popping return in reorder form,
# its delay slot left empty), then the named pipeline; gas-ep added 2026-09-23
# (mini3 80112894, nosplit).
ASSEMBLER_FAMILIES = ("gas", "gas-ep", "maspsx", "maspsx-ep")
# Compilers an assignment may pin besides the two routed ones, each with any
# CC_CONFIG camp's flags (never routed, so never a camp of its own):
#   2.95.2    native GCC 2.95.2 PSX (~/ape-tools/gcc-2.95.2-psx), text-identical
#             to PsyQ 4.6's CC1PSX on 315 Ape units at -G0/-G8
#   psyq4.1 / psyq4.3 / psyq4.4 / psyq4.6
#             the ORIGINAL PsyQ CC1PSX.EXE of that SDK release, run through the
#             Unicorn-based win32emu (~/ape-tools/psyq-orig/<4.x>/cc1, ~1-3 s a
#             call; validated 520/520 against saved Wibo outputs). Its output
#             is CRLF, which build.sh strips; cpp is 2.8.1's (-P -undef
#             -nostdinc output carries no compiler-specific text).
# Only the compiler is original: the unit still goes through the pinned
# assembler family (maspsx / gas / -ep). ASPSX.EXE itself writes SN LNK
# objects, which the ELF link cannot take, and MASPSX is the validated
# ASPSX 2.79 emulation. The assembler -G rule stays 2.8.1-only, so a gp unit
# under a pinned compiler pins "assembler_g": "-G8" explicitly. Added 2026-09-24.
PINNED_COMPILERS = ("2.95.2", "psyq4.1", "psyq4.3", "psyq4.4", "psyq4.6")


@functools.lru_cache(maxsize=1)
def _compiler_assignments():
    """Audited settings keyed by (image, address), surviving symbol renames."""
    path = ROOT / "tools" / "compiler_assignments.json"
    assignments = {}
    for image, entries in json.loads(path.read_text()).items():
        for address, entry in entries.items():
            allowed = PIN_CC1_FLAGS + (PSYQ_PIN_CC1_FLAGS
                                       if entry["compiler"].startswith("psyq") else ())
            extra = [f for f in entry["flags"] if f in allowed]
            camp_flags = entry["flags"][:len(entry["flags"]) - len(extra)]
            config = (entry["compiler"], " ".join(camp_flags))
            assembler = entry.get("assembler", "gas" if config[0] == "2.8.1" else "maspsx")
            options = {k: entry[k] for k in ASSIGNMENT_OPTIONS if k in entry}
            known = (config in CC_CONFIG.values()
                     or (config[0] in PINNED_COMPILERS
                         and config[1] in {f for _, f in CC_CONFIG.values()}))
            if (not known or not entry.get("evidence")
                    or assembler not in ASSEMBLER_FAMILIES
                    or not all(options[k] is True for k in ("sink_restores", "expand_div")
                               if k in options)
                    or options.get("assembler_g", "-G0") not in ("-G0", "-G8")
                    or (options.get("expand_div") and assembler.startswith("gas"))
                    or entry["flags"][len(camp_flags):] != extra
                    or len(set(extra)) != len(extra)):
                sys.exit(f"cc-config: invalid assignment for {image}:{address}")
            assignments[image, int(address, 16)] = (
                config[0], " ".join(entry["flags"]), assembler, options)
    return assignments


def _cc_config_for(name, lines=None, funcs=None):
    """`<version> <flags>` from an audited assignment, the 2.8.1 default, or
    (in MIXED_CAMP_IMAGES) the target-asm heuristic. The heuristic prefers
    extracted asm/funcs/ copies and then the full dump."""
    assigned = _compiler_assignments().get((IMAGE_KEY, addr_in_name(name)))
    if assigned is not None:
        return f"{assigned[0]} {assigned[1]}"
    text = _target_asm_text(name, lines, funcs)
    if re.search(r"\$gp\b", text):   # `off($gp)` loads/stores, `addiu $x, $gp, off`
        ver, flags = CC_CONFIG["gp"]
        return f"{ver} {flags}"
    if IMAGE_KEY not in MIXED_CAMP_IMAGES:
        ver, flags = CC_CONFIG["split"]
        return f"{ver} {flags}"
    ver, flags = CC_CONFIG["split" if _needs_split_codegen(text) else "macro"]
    return f"{ver} {flags}"


def _target_asm_text(name, lines=None, funcs=None):
    """The function's target asm: the extracted asm/funcs copy when it is
    still open, else its span of the image dump."""
    per_func = funcs_asm_dir() / f"{name}.s"
    if per_func.exists():
        text = per_func.read_text()
    else:
        if lines is None:
            lines, funcs, _ = parse_800()
        # src/ may use a renamed symbol (Swim_CanDive_80017850) while 800.s and
        # asm/funcs/ still use the address form, so fall back to matching on the
        # address rather than the name
        key = name
        if key not in funcs:
            want = addr_in_name(name)
            key = next((n for n in funcs
                        if addr_in_name(n) == want), None) if want is not None else None
            if key is None:
                sys.exit(f"cc-config: {name} not found in 800.s (no function at "
                         f"0x{want:08X})" if want is not None else
                         f"cc-config: {name} has no address suffix")
            p2 = funcs_asm_dir() / f"{key}.s"
            if p2.exists():
                return p2.read_text()
        text = func_asm_text(lines, funcs[key])
    return text


def _asm_config_for(name, lines=None, funcs=None):
    """Assembler family, independent of compiler version for audited units."""
    assigned = _compiler_assignments().get((IMAGE_KEY, addr_in_name(name)))
    if assigned is not None:
        return assigned[2]
    version = _cc_config_for(name, lines, funcs).split()[0]
    return "gas" if version == "2.8.1" else "maspsx"


def _as_flags_for(name, lines=None, funcs=None):
    """The assembler's -G: it, not cc1, is what turns a small extern's access
    into %gp_rel, so a gp unit needs -G8 there too. Everything else keeps -G0,
    which is also what every scalar extern in the 2,900 matched units relies on."""
    # any 2.8.1 -G8 unit is a gp unit, including one pinned with an extra flag
    # (-mhard-float, -fno-schedule-insns); 2.7.2's -G8 is the macro camp,
    # whose assembler stays -G0
    assigned = _compiler_assignments().get((IMAGE_KEY, addr_in_name(name)))
    if assigned is not None and "assembler_g" in assigned[3]:
        return assigned[3]["assembler_g"]
    cfg = _cc_config_for(name, lines, funcs).split()
    return "-G8" if cfg[0] == "2.8.1" and "-G8" in cfg[1:] else "-G0"


def _pipeline_opts_for(name):
    """The pinned pipeline flags as cc-config --assembler's trailing words."""
    assigned = _compiler_assignments().get((IMAGE_KEY, addr_in_name(name)))
    options = assigned[3] if assigned is not None else {}
    dbr = ["dbr-epilogue"] if assigned and "-fno-delayed-branch" in assigned[1].split() else []
    return dbr + [word for key, word in (("sink_restores", "sink-restores"),
                                         ("expand_div", "expand-div")) if options.get(key)]


def cmd_cc_config(args):
    def asm_config(name, lines=None, funcs=None):
        return " ".join([_asm_config_for(name, lines, funcs),
                         _as_flags_for(name, lines, funcs), *_pipeline_opts_for(name)])
    config_for = asm_config if args.assembler else _cc_config_for
    if args.name:
        print(config_for(args.name))
        return
    # every src/ unit, for build.sh. A unit is named for the function it
    # defines; a merged group shares one translation unit and one config.
    lines = funcs = None
    for src in src_files():
        if not (funcs_asm_dir() / f"{src.stem}.s").exists() and lines is None:
            lines, funcs, _ = parse_800()
        print(f"{src.stem} {config_for(src.stem, lines, funcs)}")


# ==============================================================================
# decompme: create a decomp.me scratch per function and print its URL
# ==============================================================================
# Compiler and assembler assignments are authoritative locally. Public
# decomp.me compiler presets may use a different assembler family/version;
# compare their output, but require the local complete-image verifier for a
# match. GNU-family units use the tested move/div macro compatibility pass.
# See docs/toolchain-readiness.md for the supported local pipeline contract.
#
# Scratches are created anonymously; the printed claim link makes whoever
# opens it first the owner.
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
DECOMPME_COMPILER = {"2.7.2": "gcc2.7.2-psx", "2.8.1": "gcc2.8.1-psx",
                     "2.95.2": "gcc2.95.2-psx", "psyq4.1": "psyq4.1",
                     "psyq4.3": "psyq4.3", "psyq4.4": "psyq4.4", "psyq4.6": "psyq4.6"}
DECOMPME_FLAGS = {"2.7.2": "-O2 -G8 -Wa,--aspsx-version=2.79", "2.8.1": "-O2 -G0"}


def decompme_compiler(name):
    """(compiler id, flags) for the camp this function belongs to; a pinned
    compiler (PINNED_COMPILERS) takes its pinned flags."""
    ver, *flags = _cc_config_for(name).split()
    return DECOMPME_COMPILER[ver], DECOMPME_FLAGS.get(ver, " ".join(flags))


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
    compiler, flags = decompme_compiler(name)
    payload = {
        "platform": "ps1",
        "compiler": compiler,
        "compiler_flags": flags,
        "name": name,
        "diff_label": name,
        "target_asm": asm.strip("\n") + "\n",
        "context": context,
    }
    # by address, not by path: the unit lives under its image's directory
    # (src/main/...) and may carry a renamed symbol
    src = src_by_addr().get(addr_in_name(name))
    if src is not None:  # share the current attempt; ctx.h arrives as `context`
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
    print(f"        compiler {payload['compiler']}, flags: {payload['compiler_flags']})")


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
# (asm/funcs.<image>/), a target object to objdiff against
# (<build>/funcs/), and a GNU-ld-style map tying every symbol to its object
# (<build>/mizuchi.map). All three are per image, paths included.
# All of it derives from 800.s + src/, so build.sh reruns this on every build;
# objects are only reassembled when their .s changed.

def cmd_mizuchi_prep(args):
    lines, funcs, _ = parse_800()
    # gen-link's map.json is the authoritative matched set: merged spimdisasm
    # spans put several functions in one src file, so filenames alone miss some
    map_json = BUILD / "gen" / "map.json"
    if not map_json.exists():
        sys.exit("mizuchi-prep: build/gen/map.json missing -- run build.sh first")
    mapping = json.loads(map_json.read_text())
    # Compare by ADDRESS RANGE, not by name. map.json is keyed by the C symbol,
    # which diverges from the 800.s name as soon as a function is renamed
    # (Level_CountCaughtMonkeys_800975E4 vs func_800975E4) — comparing names then
    # reports a matched function as unmatched, regenerates its asm/funcs dump and
    # the picker re-offers work already done. Ranges also cover merged spimdisasm
    # spans, where one src file supplies several 800.s functions and only the
    # first shares the span's name.
    matched_ext = sorted((i["vram"], i["vram"] + i["size"])
                         for i in mapping.values() if i["source"].startswith("src"))

    src_entries = [i for i in mapping.values() if i["source"].startswith("src")]

    def is_matched(n):
        v = vram_of(funcs[n]["start_off"])
        return any(lo <= v < hi for lo, hi in matched_ext)

    def src_entry(n):
        """The map.json entry whose address range covers n (handles both renamed
        symbols and merged spans, where several 800.s functions share one .c)."""
        v = vram_of(funcs[n]["start_off"])
        return next(i for i in src_entries if i["vram"] <= v < i["vram"] + i["size"])
    sdk_ext = sorted((i["vram"], i["vram"] + i["size"]) for i in mapping.values()
                     if i["source"].startswith("Psy-Q"))

    def sdk_linked(n):
        v = vram_of(funcs[n]["start_off"])
        return any(lo <= v < hi for lo, hi in sdk_ext)

    # SDK-linked functions come from the original Psy-Q objects — nothing to
    # decompile, so no per-function dumps or target objects for them
    unmatched = sorted(n for n in funcs if not is_matched(n) and not sdk_linked(n))

    # per-function asm; drop files for functions that have since been matched
    asm_dir = funcs_asm_dir()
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
    obj_dir = BUILD / "funcs"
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

    # GNU-ld-style map (matched -> <build>/obj, unmatched -> <build>/funcs);
    # format must satisfy Mizuchi's .text-section + symbol-line parser.
    #
    # The object paths are BUILD-relative, not the literal `build/...` they were
    # until 2026-09-03. The map file itself has always been written per image
    # (build/bns.00E000/mizuchi.map), but every object path inside it named the
    # MAIN EXE's tree, so objdiff was handed a target that does not exist there
    # and fell back to resolving the symbol by name. That is harmless while a
    # name is unique -- which is why mini1/2/3 kept landing matches -- and
    # catastrophic for KKIIDDZZ.BNS, whose modules share address slots:
    # func_8013D218 is 8 instructions in bns.00E000 and 296 in bns.0A3000, and
    # a bns.00E000 round was scored against the 296-instruction one. Claude's
    # output was correct and objdiff called all 14 picks a miss (2026-09-03).
    prefix = BUILD.relative_to(ROOT).as_posix()
    out = ["# generated by ape.py mizuchi-prep -- GNU-ld-style symbol map for Mizuchi", ""]
    for n, f in sorted(funcs.items(), key=lambda kv: kv[1]["start_off"]):
        vram = vram_of(f["start_off"])
        size = f["end_off"] - f["start_off"]
        if is_matched(n):  # source is "src (<base>.c)"; merged spans share a base
            base = re.match(r"src \((.+)\.c\)", src_entry(n)["source"]).group(1)
            obj = f"{prefix}/obj/{base}.o"
        elif sdk_linked(n):
            obj = f"{prefix}/obj/psyq_split.o"
        else:
            obj = f"{prefix}/funcs/{n}.o"
        out.append(f" .text          0x{vram:016x}      0x{size:x} {obj}")
        out.append(f"                0x{vram:016x}                {n}")
    (BUILD / "mizuchi.map").write_text("\n".join(out) + "\n")

    print(f"mizuchi-prep: {len(unmatched)} unmatched ({assembled} objects reassembled), "
          f"{sum(1 for n in funcs if is_matched(n))} matched, "
          f"map -> {(BUILD / 'mizuchi.map').relative_to(ROOT)}")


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
            sys.exit(f"mizuchi-batch: missing {p} (install per docs/matching.md)")
    return env, mizuchi, node, str(cli)


def _http_json(path, payload, base=ATLAS_URL):
    import urllib.error
    import urllib.request
    req = urllib.request.Request(base + path, data=json.dumps(payload).encode(),
                                 headers={"Content-Type": "application/json"})
    try:
        with urllib.request.urlopen(req, timeout=300) as r:
            body = json.loads(r.read())
    except urllib.error.HTTPError as e:
        sys.exit(f"mizuchi-batch: atlas {path} failed ({e.code}): {e.read().decode()[:300]}")
    if isinstance(body, dict) and body.get("error"):
        sys.exit(f"mizuchi-batch: atlas {path} failed: {body['error']}")
    return body


def _atlas_up(base=ATLAS_URL):
    import urllib.request
    try:
        urllib.request.urlopen(base + "/", timeout=2)
        return True
    except Exception:
        return False


def _atlas_serves(base, name):
    """Is the atlas at `base` serving THIS project? Loads its project and looks
    for one of our functions, streaming the response so a 42 MB db costs a few
    chunks instead of a full parse."""
    import urllib.request
    needle = f'"{name}"'.encode()
    req = urllib.request.Request(base + "/api/loadProject", data=b"{}",
                                 headers={"Content-Type": "application/json"})
    try:
        with urllib.request.urlopen(req, timeout=300) as r:
            tail = b""
            while True:
                chunk = r.read(1 << 20)
                if not chunk:
                    return False
                if needle in tail + chunk:
                    return True
                tail = chunk[-len(needle):]
    except Exception:
        return False


def _atlas_serving_config(cfg):
    """A running atlas started with exactly this image's --config, or None.

    Identity has to come from the CONFIG, not from a function name. The old
    check asked a running atlas whether it knew names[0] and reused it if so,
    which is wrong for KKIIDDZZ.BNS: its modules share address slots, so
    func_8013D000 exists in 26 segments and an atlas serving bns.092800 answers
    "yes" for a bns.07D000 pick. It was then reused with the wrong image's map,
    every prompt came back with targetObjectPath OBJECT_FILE_NOT_FOUND, and the
    round died in 20 seconds without reaching Claude once -- reported as "every
    Claude call in the pass died", which points at the CLI and not at the atlas
    (2026-09-05). Same root cause as the skip-list and mizuchi.map bugs the day
    before: a function name does not identify a function on this disc."""
    r = subprocess.run(["pgrep", "-af", "cli.js atlas"],
                       capture_output=True, text=True)
    for line in r.stdout.splitlines():
        if f"--config {cfg}" not in line:
            continue
        m = re.search(r"--port (\d+)", line)
        base = f"http://localhost:{m.group(1)}" if m else ATLAS_URL
        if _atlas_up(base):
            return base
    return None


def _atlas_endpoint(name, node, cli, cwd, env, cfg):
    """(base_url, spawned_process_or_None) for an atlas serving THIS IMAGE.

    A running server is reused only when it was started with this image's own
    config -- see _atlas_serving_config. Ports that belong to anything else
    (another image of this project, or a second decomp on the machine) are left
    alone and ours comes up on a spare port instead; otherwise every
    /api/buildPrompt resolves against the wrong map."""
    reuse = _atlas_serving_config(cfg)
    if reuse and _atlas_serves(reuse, name):
        return reuse, None
    for port in (3000, 3210, 3211, 3212):
        base = f"http://localhost:{port}"
        if _atlas_up(base):
            continue
        proc = subprocess.Popen([node, cli, "atlas", "--config", cfg,
                                 "--port", str(port)], cwd=cwd, env=env,
                                stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        for _ in range(60):
            if _atlas_up(base):
                break
            time.sleep(1)
        else:
            proc.terminate()
            continue
        if _atlas_serves(base, name):
            print(f"mizuchi-batch: atlas on {base}")
            return base, proc
        proc.terminate()
        sys.exit(f"mizuchi-batch: our own atlas does not know {name} "
                 "- stale mizuchi-db.json?")
    sys.exit("mizuchi-batch: no free port for the atlas server; another "
             "image's atlas may be holding them - `pkill -f 'cli.js atlas'` "
             "(tried 3000, 3210-3212)")


# Sony's prebuilt Psy-Q SDK libraries ("Library Programs (c) 1993-1997" string;
# the image's only syscall instructions). Known code — named by byte-matching
# the SDK's own .LIB objects (psyq-match, results in tools/psyq_names.json),
# never decompiled.
PSYQ_LIB_RANGE = range(0x80020BE8, 0x80031AA1)

# COP2 (GTE) data moves. spimdisasm marks these `handwritten instruction`, but
# they are compiler output: the Psy-Q GTE inline macros (include/inline_n.h)
# expand to exactly these. _pick_functions treats them as compilable.
COP2_MOVE = re.compile(r"\b(?:mfc2|mtc2|cfc2|ctc2|lwc2|swc2)\b")
PSYQ_NAMES = ROOT / "tools" / "psyq_names.json"
PSYQ_LINK = ROOT / "tools" / "psyq_link.json"


# ---- multi-image support ----------------------------------------------------
# tools/images.json is the inventory of every code image on the disc. The
# geometry constants at the top of this file (VRAM_BASE / FILE_BASE / IMAGE_END)
# describe the MAIN EXE only; everything below reads an image's geometry out of
# its own PS-EXE header instead, so psyq-match can target the overlays without
# disturbing the main build path.

def image_gp():
    """The $gp the selected image's code runs with (tools/images.json "gp"),
    or None. Only the three minigame overlays and the main EXE have one: main's
    is its header's gp0; mini1/mini2 inherit it (their headers say 0 and their
    code never writes $gp -- they were linked inside the main EXE's link and
    their small data sits in its .sbss); mini3's crt0 sets its own."""
    v = image_by_key(IMAGE_KEY).get("gp")
    return int(v, 16) if v else None


def image_by_key(key):
    # `bns.<OFFSET>` is one module carved out of the KKIIDDZZ.BNS container.
    # There are 50 and their load addresses are recovered rather than recorded,
    # so they are resolved from tools/bns_segments.json instead of declared in
    # tools/images.json -- see bns_segment_image.
    if key.startswith("bns."):
        return bns_segment_image(key)
    for img in images():
        if img["key"] == key:
            return img
    known = ", ".join(i["key"] for i in images())
    sys.exit(f"unknown image '{key}' (known: {known})")


# Which image the geometry globals currently describe. ape.py is a one-shot
# CLI, so selecting an image up-front and letting the existing code read the
# module globals is both the smallest change and the hardest to get subtly
# wrong -- gen-link alone reads VRAM_BASE/FILE_BASE in a dozen places.
IMAGE_KEY = "main"
ASM_DUMP = ROOT / "asm" / "800.s"


def select_image(key):
    """Point the geometry globals, the asm dump and the psyq result files at
    one image. Called before anything that reads them; `main` reproduces the
    historical values exactly."""
    global IMAGE_KEY, ASM_DUMP, VRAM_BASE, FILE_BASE, IMAGE_END
    global PSYQ_NAMES, PSYQ_LINK
    IMAGE_KEY = key
    PSYQ_NAMES, PSYQ_LINK = psyq_paths(key)
    if key == "main":
        ASM_DUMP = ROOT / "asm" / "800.s"
        VRAM_BASE, FILE_BASE, IMAGE_END = 0x80010000, 0x800, 0x800B5000
        return
    img = image_by_key(key)
    orig = ROOT / "orig" / img["file"]
    if "bns_offset" in img:
        # A carved BNS module is a header-less image: nothing precedes its
        # code, so FILE_BASE is 0 and the whole file is the loaded image. The
        # rest of the build reads only these three globals, which is why a
        # segment needs no special case anywhere downstream.
        if not orig.exists():
            sys.exit(f"select-image: orig/{img['file']} is missing — run "
                     f"`ape.py bns-carve --image {key}`")
        ASM_DUMP = ROOT / "asm" / f"{key}.s"
        if not ASM_DUMP.exists():
            sys.exit(f"select-image: {ASM_DUMP.relative_to(ROOT)} is missing — "
                     f"run `ape.py asm-sync` (build.sh does)")
        VRAM_BASE = int(img["load"], 16)
        FILE_BASE = 0
        IMAGE_END = VRAM_BASE + img["size"]
        return
    if not orig.exists():
        sys.exit(f"select-image: orig/{img['file']} is missing — run "
                 f"`ape.py extract-disc <image.bin> orig --all`")
    with open(orig, "rb") as fh:
        head = fh.read(0x800)
    _pc, _gp, t_addr, t_size = psx_exe_geometry(head)
    ASM_DUMP = ROOT / "asm" / f"{key}.s"
    if not ASM_DUMP.exists():
        sys.exit(f"select-image: {ASM_DUMP.relative_to(ROOT)} is missing — run "
                 f"`ape.py asm-sync` (build.sh does)")
    VRAM_BASE, FILE_BASE, IMAGE_END = t_addr, 0x800, t_addr + t_size


def funcs_asm_dir():
    """Per-function asm dumps for the selected image.

    Per-image, because mizuchi-prep deletes any dump not belonging to the
    image it is prepping -- sharing one directory means a `build.sh mini3`
    silently wipes the main EXE's 1,900 dumps (and with them the picker's
    entire candidate pool). main keeps the historical asm/funcs/ path, which
    mizuchi.yaml names."""
    return ROOT / "asm" / ("funcs" if IMAGE_KEY == "main" else f"funcs.{IMAGE_KEY}")


def psx_exe_geometry(data):
    """(entry_pc, gp0, text_vaddr, text_size) from a PS-EXE header."""
    if data[:8] != b"PS-X EXE":
        sys.exit("not a PS-EXE (missing 'PS-X EXE' magic)")
    return struct.unpack_from("<4I", data, 0x10)


def scan_func_starts(text, base, entry):
    """Function start addresses scanned straight out of code: every JAL target
    landing inside the image, plus the entry point. For images with no
    disassembly (the overlays -- the main EXE uses asm/800.s, which is ground
    truth and far better than any scan).

    Deliberately crude: it misses functions reached only through a function
    pointer or jump table. That is fine here because psyq-match accepts a
    placement only on a relink proof, so a loose candidate set costs search
    time and can never admit a wrong module -- the same reasoning that made
    widening the main EXE's candidate window free (see cmd_psyq_match)."""
    n = len(text) // 4
    words = struct.unpack(f"<{n}I", text[:n * 4])
    starts = {entry}
    for i, ins in enumerate(words):
        if ins >> 26 == 3:                          # JAL
            tgt = ((base >> 28) << 28) | ((ins & 0x03FFFFFF) << 2)
            if base <= tgt < base + n * 4:
                starts.add(tgt)
        elif ins == 0x03E00008:                     # jr $ra
            # whatever follows the delay slot (past any alignment padding) is
            # the next function, even if nothing ever JALs it -- that is how
            # function-pointer-only routines get into the candidate set
            j = i + 2
            while j < n and words[j] == 0:
                j += 1
            if j < n:
                starts.add(base + j * 4)
    return sorted(starts)


def cmd_image_vars(args):
    """Shell variable assignments describing one image, for build.sh to eval.

    Keeps the per-image facts (original filename, entry point, src directory)
    in tools/images.json rather than duplicated as shell constants."""
    img = image_by_key(args.image)
    entry = img["entry"]
    if not entry:
        sys.exit(f"image-vars: {img['file']} has no recorded entry point")
    print(f"ORIG_FILE={img['file']}")
    print(f"ENTRY={entry}")
    print(f"SRC_DIR={img['src']}")


def cmd_image_keys(args):
    """Every buildable image key, main first (build.sh all loops over these)."""
    for key in dump_keys():
        print(key)


def cmd_disasm(args):
    """Disassemble a code image into asm/<key>.s with spimdisasm, the way
    asm/800.s was produced for the main EXE, and (with --verify) prove the
    result reassembles to the original bytes.

    Three flags are not optional and each cost a debugging round the first
    time:
      --endian little           spimdisasm defaults to BIG endian. Wrong
                                endianness still "works": instructions decode
                                as garbage that silently becomes .word data,
                                and every .word carries the byte-swapped value.
      --instr-category r3000gte the PS1's GTE coprocessor instructions
      --no-cop0-named-registers binutils wants `mfc0 $v0, $12`, not `Status`;
                                asm/800.s uses the numeric form throughout."""
    img = image_by_key(args.image)
    src = ROOT / "orig" / img["file"]
    if not src.exists():
        sys.exit(f"disasm: orig/{img['file']} is missing — run "
                 f"`ape.py extract-disc <image.bin> orig --all`")
    data = src.read_bytes()
    if "bns_offset" in img:
        # a carved BNS module: no header, and its load address was recovered
        # by `ape.py bns-segments` rather than read off the disc
        t_off, t_addr, t_size = 0, int(img["load"], 16), len(data)
    elif data[:8] != b"PS-X EXE":
        sys.exit(f"disasm: {img['file']} has no PS-EXE header, so its load "
                 f"address is unknown — nothing to disassemble against "
                 f"(KKIIDDZZ.BNS is a container of separately-loaded modules; "
                 f"disassemble one with --image bns.<OFFSET>)")
    else:
        _pc, _gp, t_addr, t_size = psx_exe_geometry(data)
        t_off = 0x800
    tools = Path(os.environ.get("APE_TOOLS", Path.home() / "ape-tools"))
    exe = tools / "spimdisasm-venv" / "bin" / "singleFileDisasm"
    if not exe.exists():
        sys.exit(f"disasm: {exe} not found (see tools/setup_toolchain.sh)")

    out = asm_dump_path(args.image)
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        raw = tmp / f"{args.image}.text.bin"
        raw.write_bytes(data[t_off:t_off + t_size])
        subprocess.run(
            [str(exe), "--endian", "little", "--vram", f"0x{t_addr:08X}",
             "--instr-category", "r3000gte", "--no-cop0-named-registers",
             *_spim_hint_flags(args.image), str(raw), str(tmp / "out")],
            check=True, stdout=subprocess.DEVNULL)
        produced = sorted((tmp / "out").glob("*.text.s"))
        if len(produced) != 1:
            sys.exit(f"disasm: expected one .text.s, got {len(produced)}")
        out.write_text(produced[0].read_text())
        nfun = sum(1 for l in out.read_text().splitlines()
                   if l.startswith("glabel "))
        print(f"disasm: wrote {out.relative_to(ROOT)} "
              f"({out.stat().st_size:,} bytes, {nfun} functions, "
              f"text 0x{t_addr:08X} + 0x{t_size:X})")
        if not args.verify:
            return
        # round-trip proof: assemble, synthesize the address-named symbols the
        # dump references but never defines, link at the load address, compare
        as_ = tools / "binutils-mips" / "bin" / "mips-linux-gnu-as"
        ld = tools / "binutils-mips" / "bin" / "mips-linux-gnu-ld"
        nm = tools / "binutils-mips" / "bin" / "mips-linux-gnu-nm"
        objcopy = tools / "binutils-mips" / "bin" / "mips-linux-gnu-objcopy"
        obj, elf, flat = tmp / "v.o", tmp / "v.elf", tmp / "v.bin"
        # -march=mips3: the dump contains data that decoded as MIPS III-looking
        # instructions; the byte comparison below is what actually verifies it.
        # The dump is wordized first, exactly as gen-link wordizes 800_split.s,
        # so the one r3000-only opcode on the disc (`rfe`, in bns.00E000's
        # exception handler) does not fail the assemble. Assembling that
        # segment at -march=r3000 instead is not an option: spimdisasm writes
        # `.set gp=64` into every dump header and a 32-bit processor rejects it.
        asm_src = tmp / "v.s"
        asm_src.write_text("\n".join(wordize_mips3(l)
                                     for l in out.read_text().splitlines()) + "\n")
        subprocess.run([str(as_), "-EL", "-march=mips3", "-G0", "-W",
                        "-I", "include", "-o", str(obj), str(asm_src)], check=True)
        syms = subprocess.run([str(nm), str(obj)], check=True,
                              capture_output=True, text=True).stdout
        undef = tmp / "undef.ld"
        undef.write_text(_gen_undefined_text(syms, t_addr, t_addr + t_size))
        script = tmp / "link.ld"
        script.write_text("SECTIONS {\n"
                          f"  . = 0x{t_addr:08X};\n"
                          "  .text : { *(.text) }\n"
                          "  /DISCARD/ : { *(*) }\n}\n")
        subprocess.run([str(ld), "-EL", "-T", str(script), "-T", str(undef),
                        "-o", str(elf), str(obj)], check=True)
        subprocess.run([str(objcopy), "-O", "binary", str(elf), str(flat)],
                       check=True)
        want = data[t_off:t_off + t_size]
        got = flat.read_bytes()
        if got == want:
            print(f"disasm: MATCH — {len(got):,} bytes reassemble byte-identical")
        else:
            # zip() truncates to the shorter side, so a pure length difference
            # counted 0 differing bytes and printed "MISMATCH — 0 of N bytes
            # differ" — a message that says the opposite of what happened and
            # reads as catastrophic. The usual cause is benign: `as` pads the
            # last section to an alignment boundary, so the objects come out a
            # few bytes longer than the carved extent. Say which it is.
            n = sum(1 for a, b in zip(got, want) if a != b)
            if n == 0 and len(got) != len(want):
                extra = got[len(want):] if len(got) > len(want) else b""
                pad = " (trailing zero padding)" if extra and not any(extra) else ""
                print(f"disasm: LENGTH-ONLY — every one of the {min(len(got), len(want)):,} "
                      f"overlapping bytes is identical; reassembly is "
                      f"{len(got):,} bytes vs a {len(want):,}-byte extent"
                      f"{pad}. The build is unaffected; verify it with "
                      f"`bash build.sh {args.image}`.")
            else:
                sys.exit(f"disasm: MISMATCH — {n:,} of {len(want):,} bytes differ "
                         f"(reassembly {len(got):,} bytes)")


# ==============================================================================
# asm-layout / asm-regen / asm-sync: the disassembly dumps are generated, not
# committed
# ==============================================================================
# asm/800.s, asm/mini1-3.s and asm/bns.*.s are the game's code and data
# disassembled, so they are produced from the user's own disc rather than
# shipped. What the repo keeps is each dump's LAYOUT: tools/asm_layout/<key>.txt
# holds every label, directive and comment verbatim -- the recovered structure,
# which is this project's own work (function splits and merges, jump tables,
# data typed as data) -- and replaces each content line with a token that says
# how to rebuild it from the disc bytes:
#
#   =N          the next N words exactly as a fresh spimdisasm run prints them
#   @[ADDR][iN]<form>  one word (ADDR when it does not follow the previous one,
#               iN when its indent is not 4), form: `=` fresh line, `f` fresh
#               text at a different indent, `r` fresh text with the recorded
#               renames applied (spimdisasm's D_ where the dump says func_),
#               `a<tail>` `.word <label>` for a pointer word, `w<tail>` `.word 0x..`
#   hADDR N<tail> / bADDR N<tail>   a `.short` / `.byte` data line
#   |<text>     a structural line, verbatim
#
# The first line is JSON: the offset format and spimdisasm flags the dump was
# printed with (main's 800.s predates the overlays' settings), the rename map,
# and the dump's sha1. Every token derives from the disc bytes, so a layout
# carries no instruction or data from the game; asm-regen reproduces each
# committed dump byte for byte (all 47 checked 2026-09-28 before the dumps
# left git).
#
# Hand edits to structure are still made in asm/<key>.s. asm-sync (run by
# build.sh) notices an edited dump and captures it into the layout, so the
# layout is what gets committed; a dump whose layout changed underneath it
# (a pull) is regenerated. Both at once is a conflict it refuses to guess at.
ASM_LAYOUT_DIR = ROOT / "tools" / "asm_layout"
ASM_STAMPS = ROOT / "build" / "asm-stamps.json"   # local: what each dump was synced from
_LAY_CL = re.compile(r"^(\s*)/\* ([0-9A-F]+) ([0-9A-F]{8}) ([0-9A-F]{8}) \*/(.*)$")
_LAY_CS = re.compile(r"^(\s*)/\* ([0-9A-F]+) ([0-9A-F]{8}) \*/ \.(short|byte) (0x[0-9A-F]+)(.*)$")
_LAY_NAME = re.compile(r"\b(?:func|D|jtbl|T|L|sub)_([0-9A-F]{8})(?:_[A-Za-z0-9]+)?\b")
# main's 800.s was printed with file offsets and a 10-column opcode field;
# everything disassembled later uses spimdisasm's defaults
_LAY_DEFAULTS = {"main": ("file", ["--opcode-ljust", "10"])}


def asm_dump_path(key):
    return ROOT / "asm" / ("800.s" if key == "main" else f"{key}.s")


def dump_keys():
    """Every image that has a disassembly, from the committed layouts."""
    keys = sorted(p.stem for p in ASM_LAYOUT_DIR.glob("*.txt"))
    return sorted(keys, key=lambda k: (k != "main", not k.startswith("mini"), k))


def _layout_geometry(key):
    """(image bytes, file offset of .text, .text vram, .text size)."""
    img = image_by_key(key)
    orig = ROOT / "orig" / img["file"]
    if not orig.exists():
        if "bns_offset" in img:
            cmd_bns_carve(argparse.Namespace(image=key))
        else:
            sys.exit(f"asm: orig/{img['file']} is missing — run "
                     f"`ape.py extract-disc <image.bin> orig --all`")
    data = orig.read_bytes()
    if "bns_offset" in img:
        return data, 0, int(img["load"], 16), len(data)
    _pc, _gp, t_addr, t_size = psx_exe_geometry(data)
    return data, 0x800, t_addr, t_size


def _spim_hint_flags(key):
    """spimdisasm --symbol-addrs for images whose code it cannot split on its
    own: tools/spim_symbols/<key>.txt (splat symbol_addrs syntax) lists the
    real function starts. Used by both disasm and the layout regeneration so
    the first dump and asm-sync agree. bns.0B7000 is the first: one data word
    there decodes as a far branch, after which spimdisasm's jr-$ra heuristic
    never ends a function, so the whole segment came out as data."""
    hint = ROOT / "tools" / "spim_symbols" / f"{key}.txt"
    return ["--symbol-addrs", str(hint)] if hint.exists() else []


def _spim_lines(key, flags):
    """vram -> (indent, text after the comment) from a fresh spimdisasm run."""
    data, t_off, t_addr, t_size = _layout_geometry(key)
    tools = Path(os.environ.get("APE_TOOLS", Path.home() / "ape-tools"))
    exe = tools / "spimdisasm-venv" / "bin" / "singleFileDisasm"
    if not exe.exists():
        sys.exit(f"asm: {exe} not found (see tools/setup_toolchain.sh)")
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        raw = tmp / f"{key}.text.bin"
        raw.write_bytes(data[t_off:t_off + t_size])
        subprocess.run(
            [str(exe), "--endian", "little", "--vram", f"0x{t_addr:08X}",
             "--instr-category", "r3000gte", "--no-cop0-named-registers",
             *flags, *_spim_hint_flags(key), str(raw), str(tmp / "out")],
            check=True, stdout=subprocess.DEVNULL)
        text = sorted((tmp / "out").glob("*.text.s"))[0].read_text()
    out = {}
    for line in text.splitlines():
        m = _LAY_CL.match(line)
        if m:
            out[int(m.group(3), 16)] = (m.group(1), m.group(5))
    return out


def _lay_off(fmt, fo, t_off):
    return f"{fo:X}" if fmt == "file" else f"{fo - t_off:06X}"


def layout_encode(key, text, fmt, flags):
    """A dump's text -> its layout. Exits on any line it cannot derive from
    the disc bytes, rather than storing it."""
    data, t_off, t_addr, _ = _layout_geometry(key)
    fresh = _spim_lines(key, flags)
    names = {m.group(1): m.group(0) for m in _LAY_NAME.finditer(text)}
    used = {}

    def rename(t):
        def sub(m):
            n = names.get(m.group(1), m.group(0))
            if n != m.group(0):
                used[m.group(0)] = n
            return n
        return _LAY_NAME.sub(sub, t)

    out, run, expect = [], 0, None

    def flush():
        nonlocal run
        if run:
            out.append(f"={run}")
            run = 0
    for n, line in enumerate(text.split("\n")):
        m = _LAY_CL.match(line)
        ms = None if m else _LAY_CS.match(line)
        if ms:
            vram, width = int(ms.group(3), 16), 2 if ms.group(4) == "short" else 1
            fo = vram - t_addr + t_off
            val = int.from_bytes(data[fo:fo + width], "little")
            if (ms.group(2) != _lay_off(fmt, fo, t_off)
                    or ms.group(5) != f"0x{val:0{2 * width}X}"):
                sys.exit(f"asm-layout: {key} line {n + 1} is not the disc's bytes: {line!r}")
            flush()
            out.append(f"{'h' if width == 2 else 'b'}{vram:08X} {len(ms.group(1))}{ms.group(6)}")
            expect = None
            continue
        if not m:
            flush()
            out.append("|" + line)
            continue
        indent, vram, body = m.group(1), int(m.group(3), 16), m.group(5)
        fo = vram - t_addr + t_off
        if (m.group(2) != _lay_off(fmt, fo, t_off)
                or m.group(4) != data[fo:fo + 4].hex().upper()):
            sys.exit(f"asm-layout: {key} line {n + 1} is not the disc's bytes: {line!r}")
        seq = expect is not None and vram == expect
        expect = vram + 4
        fi, fb = fresh.get(vram, (None, None))
        if seq and indent == fi and body == fb:
            run += 1
            continue
        flush()
        tag = ("@" if seq else f"@{vram:08X}") + ("" if indent == "    " else f"i{len(indent)}")
        word = int.from_bytes(data[fo:fo + 4], "little")
        label = names.get(f"{word:08X}")
        ref = f" .word {label}" if label else None
        if fb is not None and body == fb and indent == fi:
            out.append(tag + "=")
        elif fb is not None and body == fb:
            out.append(tag + "f")
        elif fb is not None and body == rename(fb):
            out.append(tag + "r")
        elif ref and body.startswith(ref) and not re.match(r"[\w]", body[len(ref):len(ref) + 1]):
            used[f"@{word:08X}"] = label
            out.append(tag + "a" + body[len(ref):])
        elif body.startswith(f" .word 0x{word:08X}"):
            out.append(tag + "w" + body[len(f" .word 0x{word:08X}"):])
        else:
            sys.exit(f"asm-layout: {key} line {n + 1} cannot be rebuilt from the "
                     f"disc bytes: {line!r} (spimdisasm prints {fb!r})")
    flush()
    head = {"fmt": fmt, "flags": flags, "rename": dict(sorted(used.items())),
            "sha1": hashlib.sha1(text.encode()).hexdigest()}
    return json.dumps(head, separators=(",", ":")) + "\n" + "\n".join(out) + "\n"


def layout_decode(key, layout):
    """A layout -> the dump's text, from the disc bytes."""
    head, rest = layout.split("\n", 1)
    meta = json.loads(head)
    fmt, renames = meta["fmt"], meta["rename"]
    data, t_off, t_addr, _ = _layout_geometry(key)
    fresh = _spim_lines(key, meta["flags"])

    def line(vram, indent, body):
        fo = vram - t_addr + t_off
        return (f"{indent}/* {_lay_off(fmt, fo, t_off)} {vram:08X} "
                f"{data[fo:fo + 4].hex().upper()} */{body}")
    out, vram = [], None
    for tok in rest.split("\n")[:-1]:
        kind = tok[0]
        if kind == "|":
            out.append(tok[1:])
        elif kind == "=":
            for _ in range(int(tok[1:])):
                vram += 4
                indent, body = fresh[vram]
                out.append(line(vram, indent, body))
        elif kind in "hb":
            v, width = int(tok[1:9], 16), 2 if kind == "h" else 1
            m = re.match(r"(\d+)(.*)$", tok[10:])
            fo = v - t_addr + t_off
            val = int.from_bytes(data[fo:fo + width], "little")
            out.append(f"{' ' * int(m.group(1))}/* {_lay_off(fmt, fo, t_off)} {v:08X} */ "
                       f".{'short' if width == 2 else 'byte'} 0x{val:0{2 * width}X}{m.group(2)}")
            vram = None
        else:
            m = re.match(r"@([0-9A-F]{8})?(?:i(\d+))?(.)(.*)$", tok)
            vram = int(m.group(1), 16) if m.group(1) else vram + 4
            indent = " " * int(m.group(2)) if m.group(2) else "    "
            form, tail = m.group(3), m.group(4)
            fi, fb = fresh.get(vram, (None, None))
            word = int.from_bytes(data[vram - t_addr + t_off:][:4], "little")
            if form == "=":
                indent, body = fi, fb
            elif form == "f":
                body = fb
            elif form == "r":
                body = _LAY_NAME.sub(lambda n: renames.get(n.group(0), n.group(0)), fb)
            elif form == "a":
                body = f" .word {renames[f'@{word:08X}']}{tail}"
            else:
                body = f" .word 0x{word:08X}{tail}"
            out.append(line(vram, indent, body))
    text = "\n".join(out)
    if hashlib.sha1(text.encode()).hexdigest() != meta["sha1"]:
        sys.exit(f"asm-regen: {key} came out different from the dump its layout "
                 f"was captured from — is orig/ from the same disc (SCES-01564)?")
    return text


def _layout_path(key):
    return ASM_LAYOUT_DIR / f"{key}.txt"


def _layout_capture(key):
    dump = asm_dump_path(key)
    lp = _layout_path(key)
    if lp.exists():
        meta = json.loads(lp.read_text().split("\n", 1)[0])
        fmt, flags = meta["fmt"], meta["flags"]
    else:
        fmt, flags = _LAY_DEFAULTS.get(key, ("text", []))
    lay = layout_encode(key, dump.read_text(), fmt, flags)
    ASM_LAYOUT_DIR.mkdir(parents=True, exist_ok=True)
    lp.write_text(lay)
    return lay


def _stamps():
    try:
        return json.loads(ASM_STAMPS.read_text())
    except (OSError, ValueError):
        return {}


def _stamp(key, layout, text):
    """Record that asm/<key>.s and its layout agreed (as these hashes)."""
    s = _stamps()
    s[key] = {"layout": hashlib.sha1(layout.encode()).hexdigest(),
              "dump": hashlib.sha1(text.encode()).hexdigest()}
    ASM_STAMPS.parent.mkdir(parents=True, exist_ok=True)
    ASM_STAMPS.write_text(json.dumps(s, indent=1, sort_keys=True) + "\n")


def _regen(key):
    lay = _layout_path(key).read_text()
    text = layout_decode(key, lay)
    dump = asm_dump_path(key)
    dump.parent.mkdir(parents=True, exist_ok=True)
    dump.write_text(text)
    _stamp(key, lay, text)
    return dump


def _keys_arg(args, cmd):
    if args.all:
        return dump_keys()
    if not args.image:
        sys.exit(f"{cmd}: give --image KEY or --all")
    return [args.image]


def cmd_asm_layout(args):
    """Capture asm/<key>.s into tools/asm_layout/<key>.txt -- after a hand
    edit to the dump's structure (asm-sync also does this on its own)."""
    for key in _keys_arg(args, "asm-layout"):
        dump = asm_dump_path(key)
        if not dump.exists():
            sys.exit(f"asm-layout: {dump.relative_to(ROOT)} is missing")
        text = dump.read_text()
        lay = _layout_capture(key)
        if layout_decode(key, lay) != text:
            sys.exit(f"asm-layout: {key} does not round-trip — layout not trusted")
        _stamp(key, lay, text)
        print(f"asm-layout: {key} -> {_layout_path(key).relative_to(ROOT)} "
              f"({len(lay):,} bytes, round-trip identical)")


def cmd_asm_regen(args):
    """Rebuild asm/<key>.s from the disc bytes and its committed layout,
    discarding any uncaptured edits to the dump."""
    for key in _keys_arg(args, "asm-regen"):
        if not _layout_path(key).exists():
            sys.exit(f"asm-regen: {_layout_path(key).relative_to(ROOT)} is missing")
        dump = _regen(key)
        print(f"asm-regen: {dump.relative_to(ROOT)} ({dump.stat().st_size:,} bytes)")


def cmd_asm_sync(args):
    """Bring every dump and its layout into agreement (build.sh runs this).

    missing dump                        -> generate it
    dump matches the layout             -> nothing to do
    dump edited, layout as last synced  -> capture the edit into the layout
    layout changed, dump as last synced -> regenerate the dump (a pull)
    both changed, or never synced       -> stop and say how to resolve it"""
    stamps = _stamps()
    for key in dump_keys():
        lp, dump = _layout_path(key), asm_dump_path(key)
        lay = lp.read_text()
        if not dump.exists():
            _regen(key)
            print(f"asm-sync: generated {dump.relative_to(ROOT)}")
            continue
        text = dump.read_text()
        have = hashlib.sha1(text.encode()).hexdigest()
        lay_sha = hashlib.sha1(lay.encode()).hexdigest()
        st = stamps.get(key, {})
        if have == json.loads(lay.split("\n", 1)[0])["sha1"]:
            if st != {"layout": lay_sha, "dump": have}:
                if st.get("layout") not in (None, lay_sha):
                    # the layout's body changed but its recorded sha1 did not (a hand edit to the layout itself):
                    # decoding it must still give this dump, or a fresh clone's first build fails
                    try:
                        same = layout_decode(key, lay) == text
                    except SystemExit:
                        same = False
                    if not same:
                        sys.exit(f"asm-sync: {lp.relative_to(ROOT)} was edited but no longer reproduces "
                                 f"{dump.relative_to(ROOT)}; edit the dump and let asm-sync capture it instead")
                _stamp(key, lay, text)
            continue
        if st.get("layout") == lay_sha:
            _stamp(key, _layout_capture(key), text)
            print(f"asm-sync: captured the edits to {dump.relative_to(ROOT)} "
                  f"into {lp.relative_to(ROOT)} — commit the layout")
            continue
        if st.get("dump") == have:
            _regen(key)
            print(f"asm-sync: {lp.relative_to(ROOT)} changed — regenerated "
                  f"{dump.relative_to(ROOT)}")
            continue
        sys.exit(f"asm-sync: {dump.relative_to(ROOT)} does not match "
                 f"{lp.relative_to(ROOT)}, and both may have changed since the "
                 f"last sync. Keep the dump's edits with `ape.py asm-layout "
                 f"--image {key}`, or discard them with `ape.py asm-regen "
                 f"--image {key}`.")


def psyq_paths(key):
    """Where an image's psyq-match results live. The main EXE keeps the
    historical filenames (gen-link and progress read them by name)."""
    if key == "main":
        # the literal filenames, NOT the PSYQ_NAMES/PSYQ_LINK globals:
        # select_image() rebinds those, so returning them made psyq_paths("main")
        # answer with whatever image was selected last. Harmless while one
        # process only ever touched one image; `progress` now reads all five in
        # one run, and it silently gave the main EXE mini2's SDK map.
        return (ROOT / "tools" / "psyq_names.json",
                ROOT / "tools" / "psyq_link.json")
    return (ROOT / "tools" / f"psyq_names.{key}.json",
            ROOT / "tools" / f"psyq_link.{key}.json")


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


def _psyq_expr(d, p):
    """Parse a reloc expression tree. Leaves: ('const', v), ('sym', id),
    ('sectbase'|'sectstart'|'sectend', id); nodes: (op, first, second)."""
    op = d[p]; p += 1
    if op == 0:
        return ("const", struct.unpack_from("<I", d, p)[0]), p + 4
    if op == 2:
        return ("sym", struct.unpack_from("<H", d, p)[0]), p + 2
    if op == 4:
        return ("sectbase", struct.unpack_from("<H", d, p)[0]), p + 2
    if op == 12:
        return ("sectstart", struct.unpack_from("<H", d, p)[0]), p + 2
    if op == 22:
        return ("sectend", struct.unpack_from("<H", d, p)[0]), p + 2
    if op in (36, 38, 44, 46, 48, 50):
        a, p = _psyq_expr(d, p)
        b, p = _psyq_expr(d, p)
        return ({36: "shr", 38: "shl", 44: "add", 46: "sub", 48: "mul",
                 50: "div"}[op], a, b), p
    raise ValueError(f"unknown expr op {op}")


def _psyq_linearize(expr):
    """Reduce an expression to (const, {term: coeff}). psyq binary ops apply
    the SECOND-parsed operand first — sub means second - first, proven on
    LIBGTE's rsin_tbl-0x1000 lo16 site (0x9E90 plain vs 0x8E90 sub)."""
    kind = expr[0]
    if kind == "const":
        return expr[1], {}
    if kind in ("sym", "sectbase", "sectstart", "sectend"):
        return 0, {expr: 1}
    if kind in ("add", "sub"):
        c1, t1 = _psyq_linearize(expr[1])
        c2, t2 = _psyq_linearize(expr[2])
        sign = 1 if kind == "add" else -1
        for k, v in t1.items():
            t2[k] = t2.get(k, 0) + sign * v
            if t2[k] == 0:
                del t2[k]
        return c2 + sign * c1, t2
    if kind in ("div", "shr", "shl", "mul"):
        c1, t1 = _psyq_linearize(expr[1])
        c2, t2 = _psyq_linearize(expr[2])
        if t1 or t2:
            raise ValueError(f"non-linear reloc expression: {expr}")
        return {"div": c2 // c1 if c1 else 0, "shr": c2 >> c1,
                "shl": c2 << c1, "mul": c2 * c1}[kind], {}
    raise ValueError(f"cannot linearize: {expr}")


def _psyq_parse_obj(d):
    """Parse an LNK v2 object into (sections {id: [name, bytes]}, exports,
    locals, imports {sym id: name}, relocs [(section, type, offset, expr)]).
    exports/locals are [(name, section, offset)]; bss symbols (tag 48) are
    treated as imports — their placement is an unknown the solver derives."""
    if d[:4] != b"LNK\x02":
        raise ValueError("not LNK v2")
    p = 4
    sections, exports, locals_, imports, relocs = {}, [], [], {}, []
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
            expr, p = _psyq_expr(d, p)
            relocs.append((cur, rtype, off, expr))
        elif tag == 12:                # export: u16 sym, u16 sect, u32 off, str
            _, sect, off = struct.unpack_from("<HHI", d, p); p += 8
            n = d[p]; p += 1
            exports.append((d[p:p + n].decode("ascii", "replace"), sect, off))
            p += n
        elif tag == 14:                # import: u16 sym, str
            num = struct.unpack_from("<H", d, p)[0]; p += 2
            n = d[p]; p += 1
            imports[num] = d[p:p + n].decode("ascii", "replace"); p += n
        elif tag == 16:                # section: u16 id, u16 group, u8 align, str
            sid = struct.unpack_from("<H", d, p)[0]; p += 4
            p += 1
            n = d[p]; p += 1
            sections[sid] = [d[p:p + n].decode("ascii", "replace"), bytearray()]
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
            num = struct.unpack_from("<H", d, p)[0]; p += 8
            n = d[p]; p += 1
            imports[num] = d[p:p + n].decode("ascii", "replace"); p += n
        else:
            raise ValueError(f"unknown tag {tag} at {p - 1}")
    return sections, exports, locals_, imports, relocs


def _psyq_mask(nbytes, relocs, sid):
    """0xFF where object bytes are link-invariant, zeroed where the linker
    patches: full words (type 16), j/jal targets (74, low 26 bits), and the
    16-bit halves of lui/addiu pairs (82/84) or gp-relative ops (100)."""
    mask = bytearray(b"\xff" * nbytes)
    for cur, rtype, off, _ in relocs:
        if cur != sid or off >= nbytes:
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
    """Every module with a .text section across all .LIB files in libdir:
    [(lib, module, {parsed obj parts}, text sid, text bytes, mask, syms)]."""
    mods = []
    for lib in sorted(libdir.glob("*.[Ll][Ii][Bb]")):
        try:
            modules = list(_psyq_parse_lib(lib))
        except ValueError as e:
            print(f"psyq-match: skipping {e}")
            continue
        for modname, lnk in modules:
            try:
                sections, exports, locals_, imports, relocs = _psyq_parse_obj(lnk)
            except ValueError as e:
                print(f"psyq-match: skipping {lib.name}:{modname} ({e})")
                continue
            for sid, (sname, sbytes) in sections.items():
                if sname != ".text" or len(sbytes) < 8:
                    continue
                syms = sorted(
                    {(off, nm) for nm, sect, off in exports if sect == sid}
                    | {(off, nm) for nm, sect, off in locals_ if sect == sid})
                # symbol-less modules (all-static .text, e.g. LIBPAD:PADIF)
                # are kept too — they anchor on function boundaries instead
                mods.append((lib.stem.upper(), modname,
                             (sections, exports, locals_, imports, relocs),
                             sid, bytes(sbytes),
                             _psyq_mask(len(sbytes), relocs, sid), syms))
    return mods


# apply-side formulas, shared by the solver's relink proof and gen-link's
# build-time relinking (hi16 uses the carry-adjusted convention — verified
# byte-exact across all 125 accepted modules)
def _psyq_apply(out, rtype, off, v, gp0):
    w = struct.unpack_from("<I", out, off)[0]
    if rtype == 16:
        struct.pack_into("<I", out, off, v & 0xFFFFFFFF)
    elif rtype == 74:
        struct.pack_into("<I", out, off,
                         (w & 0xFC000000) | ((v >> 2) & 0x03FFFFFF))
    elif rtype == 82:
        struct.pack_into("<I", out, off,
                         (w & 0xFFFF0000) | (((v + 0x8000) >> 16) & 0xFFFF))
    elif rtype == 84:
        struct.pack_into("<I", out, off, (w & 0xFFFF0000) | (v & 0xFFFF))
    elif rtype == 100:
        struct.pack_into("<I", out, off, (w & 0xFFFF0000) | ((v - gp0) & 0xFFFF))
    else:
        raise ValueError(f"reloc type {rtype}")


def _psyq_try_relink(mod_parts, text_sid, body, mask, hit, known_syms,
                     exe_word, exe_half, exe_bytes, gp0):
    """Solve every unknown for a placement at `hit` from the EXE's reloc
    sites, then re-apply all relocations. Returns (env, free_sym_names) only
    if the result is byte-identical to the EXE — the relink proof. Tiny
    modules whose only evidence is masked bytes AND whose imports cannot be
    cross-checked against known_syms are rejected as ambiguous."""
    sections, exports, locals_, imports, relocs = mod_parts
    env = {("sectbase", text_sid): hit,
           ("sectstart", text_sid): hit,
           ("sectend", text_sid): hit + len(body)}

    def term_value(t):
        if t in env:
            return env[t]
        if t[0] == "sym" and imports.get(t[1]) in known_syms:
            return known_syms[imports[t[1]]]
        return None

    lin = []
    for sect, rtype, off, expr in relocs:
        if sect != text_sid:
            continue
        try:
            const, terms = _psyq_linearize(expr)
        except ValueError:
            return None
        lin.append((rtype, off, const, terms))

    pending = []
    for rtype, off, const, terms in lin:
        unknown = [t for t in terms if term_value(t) is None]
        if not unknown:
            continue
        if len(unknown) > 1 or terms[unknown[0]] != 1:
            return None
        t = unknown[0]
        others = const + sum(term_value(k) * c for k, c in terms.items() if k != t)
        site = hit + off
        if rtype == 16:
            env[t] = (exe_word(site) - others) & 0xFFFFFFFF
        elif rtype == 74:
            v = ((exe_word(site) & 0x03FFFFFF) << 2) | (site & 0xF0000000)
            env[t] = (v - others) & 0xFFFFFFFF
        elif rtype == 100:
            env[t] = (gp0 + exe_half(site) - others) & 0xFFFFFFFF
        else:
            pending.append((rtype, off, t, others))

    # hi/lo pairs sharing the same (term, constant part) pin the remainder
    by_key = {}
    for rtype, off, t, others in pending:
        if term_value(t) is None:
            by_key.setdefault((t, others), {}).setdefault(rtype, []).append(off)
    for (t, others), d in by_key.items():
        if term_value(t) is not None or 82 not in d or 84 not in d:
            continue
        hi = exe_word(hit + d[82][0]) & 0xFFFF
        lo = exe_half(hit + d[84][0])
        env[t] = ((hi << 16) + lo - others) & 0xFFFFFFFF

    free = {}
    for rtype, off, const, terms in lin:
        for t in terms:
            if t[0] == "sym" and imports.get(t[1]) not in known_syms and t in env:
                free[t] = imports.get(t[1], f"sym{t[1]}")
    unmasked = sum(1 for m in mask if m == 0xFF)
    if free and unmasked < 32:
        return None

    out = bytearray(body)
    for rtype, off, const, terms in lin:
        v = const
        for k, c in terms.items():
            tv = term_value(k)
            if tv is None:
                return None
            v += tv * c
        try:
            _psyq_apply(out, rtype, off, v & 0xFFFFFFFF, gp0)
        except ValueError:
            return None
    if bytes(out) != exe_bytes(hit, len(body)):
        return None
    return env, free


# ---- header-less images: KKIIDDZZ.BNS --------------------------------------
# The BNS is a container of sector-aligned overlay modules with no PS-EXE
# header, and the game loads different modules into the SAME address slot, so
# there is no single file->vaddr mapping to hand the matcher. The way in is
# that a placement's own bytes carry its address: a jal relocated against
# `sectbase + const` encodes the finished absolute target, so the module's
# base is `target - const`, and the relink proof then either confirms that
# address byte-for-byte or throws the placement away. Matching the BNS
# therefore *recovers* load addresses instead of requiring them -- which is
# the thing blocking the image, so the pass is worth running even though the
# BNS carries very little SDK code.


def _psyq_word_index(data):
    """{aligned word value: [file offsets]} over a whole image."""
    n = len(data) // 4
    idx = {}
    for i, w in enumerate(struct.unpack(f"<{n}I", data[:n * 4])):
        idx.setdefault(w, []).append(i * 4)
    return idx


def _psyq_placements(body, mask, data, index):
    """Every 4-aligned file offset where `body` matches `data` everywhere the
    linker does not patch.

    Anchored on the module's rarest link-invariant word: if the module is
    present then every unmasked word of it is present too, so anchoring cannot
    miss a placement, while a module that is absent costs one dict lookup
    instead of a scan across the image."""
    anchors = [k for k in range(0, len(body) - 3, 4)
               if mask[k:k + 4] == b"\xff\xff\xff\xff"]
    if not anchors:
        return []                      # nothing link-invariant to anchor on
    key = min(anchors, key=lambda k: len(
        index.get(struct.unpack_from("<I", body, k)[0], ())))
    word = struct.unpack_from("<I", body, key)[0]
    out = []
    for site in index.get(word, ()):
        off = site - key
        if off < 0 or off % 4 or off + len(body) > len(data):
            continue
        if all(x & m == b & m
               for x, b, m in zip(data[off:off + len(body)], body, mask)):
            out.append(off)
    return out


def _psyq_self_base(parts, sid, data, off):
    """The .text vaddr a placement at file offset `off` implies, read straight
    off its own jal sites: a jal relocated against `sectbase + const` holds the
    finished absolute address, so base = target - const. PS1 code runs in
    KSEG0, which supplies the top nibble the 26-bit field drops. Returns a
    value only when every such site agrees -- one disagreement means this is
    not the module."""
    relocs = parts[4]
    seen = set()
    for sect, rtype, roff, expr in relocs:
        if sect != sid or rtype != 74:
            continue
        try:
            const, terms = _psyq_linearize(expr)
        except ValueError:
            return None
        if terms != {("sectbase", sid): 1}:
            continue
        word = struct.unpack_from("<I", data, off + roff)[0]
        seen.add(((0x80000000 | ((word & 0x03FFFFFF) << 2)) - const)
                 & 0xFFFFFFFF)
    return seen.pop() if len(seen) == 1 else None


def _bns_segments(data):
    """The container's module boundaries: a module is padded with zeros out to
    the next 2 KB sector, so every sector-aligned offset that ends a run of
    zeros starts one. Used only to report which segment a proven placement
    pins -- the matcher itself never needs the segmentation."""
    starts, run = [0], None
    for off in range(0, len(data), 4):
        if struct.unpack_from("<I", data, off)[0] == 0:
            if run is None:
                run = off
        else:
            if run is not None and off - run >= 32 and off % 2048 == 0:
                starts.append(off)
            run = None
    starts = sorted(set(starts))
    return [(s, starts[i + 1] if i + 1 < len(starts) else len(data))
            for i, s in enumerate(starts)]


def _psyq_func_starts(data, lo, hi):
    """Function starts inside [lo, hi): whatever follows a `jr $ra` delay slot
    once any alignment padding is skipped. Same rule as scan_func_starts, on
    file offsets instead of addresses."""
    out = {lo}
    for off in range(lo, hi - 8, 4):
        if struct.unpack_from("<I", data, off)[0] == 0x03E00008:
            j = off + 8
            while j < hi and struct.unpack_from("<I", data, j)[0] == 0:
                j += 4
            if j < hi:
                out.add(j)
    return sorted(out)


# ==============================================================================
# bns-segments: recover where each KKIIDDZZ.BNS module loads
# ==============================================================================
# Nothing on the disc records it -- the container has no header and the loader
# assigns each module a base at runtime. psyq-match proves an address whenever
# a module happens to carry SDK code, but only 2 of the 50 segments do. The
# other 48 come out of the game code itself, on the same principle: a `jal` is
# assembled with its FINISHED absolute target, so under the correct base every
# call that stays inside the segment lands exactly on a function start.
#
# That is a sharp test, not a heuristic. Function starts are ~1.5% of a
# segment's words, so a base satisfying 70 calls at once is not a coincidence,
# and a wrong base is refuted immediately by the calls that miss. The earlier
# whole-file base search failed (6% against a 1.2% control) because it asked
# one base to explain all 50 modules; asked per segment, the same test answers.
#
# The loader reuses two slots -- a module at 0x80136000 and one at 0x8013D000
# are resident together, which is why they call into each other. Candidates are
# those two plus whatever the calls themselves vote for, so a third slot would
# be found rather than forced into one of the known two.

BNS_SLOTS = (0x80136000, 0x8013D000)
BNS_RAM = (0x80130000, 0x80160000)     # addresses an overlay can occupy at all
BNS_SEGMENTS = ROOT / "tools" / "bns_segments.json"


def _bns_used_end(data, start, end):
    """A module is zero-padded out to its next 2 KB sector; the padding is not
    part of what gets loaded."""
    while end > start and data[end - 4:end] == b"\x00\x00\x00\x00":
        end -= 4
    return end


def _bns_call_targets(data, start, end):
    """Every jal's absolute target. The 26-bit field carries all but the top
    nibble, and that comes from the delay slot's own PC -- 0x8 throughout PS1
    RAM -- so the target is fully determined without knowing where we are."""
    out = []
    for off in range(start, end, 4):
        w = struct.unpack_from("<I", data, off)[0]
        if w >> 26 == 3:
            out.append(0x80000000 | ((w & 0x03FFFFFF) << 2))
    return out


def _bns_score_base(base, start, end, starts, targets, main_lo, main_hi):
    """(hit, miss, stray) for one candidate base, counting only targets in
    overlay RAM -- the ones this base is answerable for.

    Measured across all 50 modules, no segment ever calls a *different*
    resident overlay, so every overlay-RAM target should be its own: hit if it
    lands on a function start under this base, miss if it lands anywhere else.
    Misses are the falsifier, and for a correct base there are almost none.

    `stray` is separate and belongs to no base: targets like 0x8C3C3C3C that
    are not plausible code addresses at all. Those are the segment's DATA being
    read as instructions -- 0x8C3C3C3C alone accounts for 312 of them -- so a
    high stray count measures how much data a module carries, not how wrong the
    base is. Scoring against it would reject data-heavy modules for no reason."""
    hit = miss = stray = 0
    size = end - start
    for t in targets:
        if main_lo <= t < main_hi:
            continue                       # back into the resident main EXE
        if not BNS_RAM[0] <= t < BNS_RAM[1]:
            stray += 1
        elif base <= t < base + size and start + (t - base) in starts:
            hit += 1
        else:
            miss += 1
    return hit, miss, stray


def _bns_recover(data, segs, main_lo, main_hi):
    """Solve every segment's load address. Yields one dict per segment."""
    pinned = {}
    if (ROOT / "tools" / "psyq_link.bns.json").exists():
        for info in json.loads((ROOT / "tools" / "psyq_link.bns.json").read_text()).values():
            if info.get("segment"):
                pinned[int(info["segment"], 16)] = int(info["segment_vaddr"], 16)

    for start, seg_end in segs:
        end = _bns_used_end(data, start, seg_end)
        starts = set(_psyq_func_starts(data, start, end))
        targets = _bns_call_targets(data, start, end)
        inside = [t for t in targets if not main_lo <= t < main_hi]

        # candidates: the known slots, plus every base some call would need in
        # order to land on some function start (the winner is the base the most
        # calls agree on, which is what the scoring below then has to survive)
        votes = collections.Counter()
        for t in inside:
            for f in starts:
                b = t - (f - start)
                if BNS_RAM[0] <= b < BNS_RAM[1]:
                    votes[b] += 1
        cands = set(BNS_SLOTS) | {b for b, _ in votes.most_common(4)}

        best = None
        for base in sorted(cands):
            hit, miss, stray = _bns_score_base(base, start, end, starts,
                                               targets, main_lo, main_hi)
            rank = (hit - 3 * miss, hit, -miss)
            if best is None or rank > best[0]:
                best = (rank, base, hit, miss, stray)
        _, base, hit, miss, stray = best

        # a base has to explain nearly every overlay-RAM call, not merely
        # collect a few: 12 of them at 90% is already odds of millions to one
        # against, since function starts are ~1.5% of a module's words
        ram = hit + miss
        if ram >= 12 and hit >= ram * 0.90:
            verdict = "proven"
        elif ram >= 4 and hit >= ram * 0.90:
            verdict = "likely"
        else:
            verdict = "unresolved"
            # never hand a guessed address to the build: an image built at the
            # wrong base still assembles and still "verifies", because the
            # disassembly round-trips whatever base it was given
            base = None

        yield {"start": start, "seg_end": seg_end, "end": end, "starts": starts,
               "base": base, "hit": hit, "miss": miss, "stray": stray,
               "calls": ram, "verdict": verdict,
               "relink": pinned.get(start)}


# Load addresses observed in the running game for modules too small for the
# call test to place: with the room loaded in PCSX-Redux, the segment's bytes
# sit in RAM at this address (docs/backlog.md, "Unplaced BNS segments").
# Applied only where the call test returns 'unresolved'; a call-test verdict
# that disagrees stops bns-segments, as a relink proof does.
BNS_RUNTIME_LOADS = {
    0x0B7000: 0x80144000,  # room 0x56: 6,560 / 6,572 bytes (3 run-time pointer words differ)
    0x0C3000: 0x8013D000,  # Time Station rooms 0x58 / 0x5A / 0x5B: its handler starts mode 0x15
    0x092000: 0x8013D000,  # room 0x45: 1,823 / 1,844 bytes
    0x0A2800: 0x8013D000,  # room 0x4D: all 968 bytes
    0x0C2000: 0x8013D000,  # room 0x13, Buzz Attack race (game mode 0xB): 3,884 / 3,892 bytes
    # Never loaded by the retail game: seen after pointing D_800AFB10_modeTable entries at their
    # KKIIDDZZ file in RAM, so Game_Main read the file to its mode-module address
    0x00C800: 0x80136000,  # file 0x184, mode 7's own entry: all 1,032 bytes ("STAGE0 Demo")
    0x0D9000: 0x80136000,  # file 0x1B0, in no table: 809 / 812 bytes (one run-time pointer word)
}


def cmd_bns_segments(args):
    """Split KKIIDDZZ.BNS into its modules and recover each one's load address,
    writing tools/bns_segments.json. That file is what makes a segment
    buildable: `build.sh bns.<OFFSET>` reads its base from there."""
    img = image_by_key("bns")
    src = ROOT / "orig" / img["file"]
    if not src.exists():
        sys.exit(f"bns-segments: orig/{img['file']} is missing — run "
                 f"`ape.py extract-disc <image.bin> orig --all`")
    data = src.read_bytes()
    main = image_by_key("main")
    main_lo = int(main["load"], 16)
    main_hi = main_lo + main["size"]
    segs = _bns_segments(data)
    names = {}
    npath = ROOT / "tools" / "psyq_names.bns.json"
    if npath.exists():
        names = {int(k, 16) for k in json.loads(npath.read_text())}

    rows = list(_bns_recover(data, segs, main_lo, main_hi))
    print(f"bns-segments: {len(segs)} modules in {len(data):,} bytes; every "
          f"call that stays inside a module must land on a function start")
    print(f"{'segment':>9} {'size':>7} {'funcs':>5} {'calls':>5} {'hit':>5} "
          f"{'miss':>4} {'base':>10} {'verdict':>10}  {'todo<=25':>8}")
    out, conflicts = {}, []
    for r in rows:
        # how much undecompiled easy work the segment holds, which is what
        # decides where a batch goes next
        starts = sorted(r["starts"])
        todo = 0
        for i, st in enumerate(starts):
            nxt = starts[i + 1] if i + 1 < len(starts) else r["end"]
            if st not in names and (nxt - st) // 4 <= 25:
                todo += 1
        if r["relink"] is not None and r["base"] not in (None, r["relink"]):
            conflicts.append((r["start"], r["base"], r["relink"]))
        base = r["relink"] if r["relink"] is not None else r["base"]
        verdict = "relink" if r["relink"] is not None else r["verdict"]
        seen = BNS_RUNTIME_LOADS.get(r["start"])
        if seen is not None and r["relink"] is None:
            if r["base"] is not None and r["base"] != seen:
                conflicts.append((r["start"], r["base"], seen))
            elif verdict == "unresolved":
                base, verdict = seen, "runtime"
        print(f"  0x{r['start']:06X} {r['end'] - r['start']:7d} "
              f"{len(r['starts']):5d} {r['calls']:5d} {r['hit']:5d} "
              f"{r['miss']:4d} {base and f'0x{base:08X}' or '—':>10} "
              f"{verdict:>10}  {todo:8d}")
        out[f"0x{r['start']:06X}"] = {
            "end": f"0x{r['seg_end']:06X}",
            "size": r["end"] - r["start"],
            "load": f"0x{base:08X}" if base is not None else None,
            "confidence": verdict,
            "funcs": len(r["starts"]),
            "todo_small": todo,
            "calls_in_ram": r["calls"], "hit": r["hit"], "miss": r["miss"],
            "calls_stray": r["stray"],
        }
    if conflicts:
        for s, b, p in conflicts:
            print(f"bns-segments: CONFLICT at 0x{s:06X} — calls say "
                  f"0x{b:08X}, relink proof says 0x{p:08X}")
        sys.exit("bns-segments: the call test disagrees with a relink proof; "
                 "the proof wins, but the disagreement must be understood first")
    tally = collections.Counter(v["confidence"] for v in out.values())
    BNS_SEGMENTS.write_text(json.dumps({"_note": [
        "Where each KKIIDDZZ.BNS module loads, and how we know. Generated by",
        "`ape.py bns-segments` -- do not edit by hand.",
        "",
        "confidence: 'relink' = a Psy-Q module inside it relinked byte-exact at",
        "that address (psyq-match, the strongest proof available); 'proven' =",
        "every call staying inside the module lands on a function start, with",
        "hit/miss below; 'likely' = the same test on too few calls to be sure;",
        "'unresolved' = the module makes too few internal calls to place;",
        "'runtime' = too few calls, but the module's bytes were found at that",
        "address in RAM with its room (or, for two unused modules, a mode table",
        "entry pointed at its file) loaded in PCSX-Redux (BNS_RUNTIME_LOADS).",
        "",
        "calls_in_ram = hit + miss: calls whose target is an overlay address, so",
        "this module's own (no module ever calls a different resident overlay).",
        "calls_stray are targets that are not plausible code addresses at all --",
        "0x8C3C3C3C and friends -- i.e. the module's DATA read as instructions.",
        "They belong to no base and are not scored; a high count just means the",
        "module carries a lot of data.",
        "",
        "Build one with `bash build.sh bns.<OFFSET>`, e.g. bns.000000.",
    ], "segments": out}, indent=1) + "\n")
    print(f"bns-segments: {dict(tally)} — wrote "
          f"{BNS_SEGMENTS.relative_to(ROOT)}")


SRC_LAYOUT = ROOT / "tools" / "src_layout.json"


def _src_layout():
    """tools/src_layout.json: the subfolder groups per image and the BNS folder names."""
    if not SRC_LAYOUT.exists():
        return {"groups": {}, "bns_dirs": {}}
    return json.loads(SRC_LAYOUT.read_text())


def bns_segment_image(key):
    """An images.json-shaped entry for one KKIIDDZZ.BNS segment.

    Segments are not listed in images.json: there are 50 of them, they are
    discovered rather than declared, and the container itself already has an
    entry there. `bns.<OFFSET>` resolves through tools/bns_segments.json
    instead, and every segment's work lives under src/bns/<OFFSET>[_name]/
    (the name from tools/src_layout.json's bns_dirs)."""
    off = key.split(".", 1)[1]
    if not BNS_SEGMENTS.exists():
        sys.exit(f"unknown image '{key}' — run `ape.py bns-segments` first, "
                 f"which recovers each KKIIDDZZ.BNS module's load address")
    segs = json.loads(BNS_SEGMENTS.read_text())["segments"]
    seg = segs.get(f"0x{off}")
    if seg is None:
        known = ", ".join(f"bns.{k[2:]}" for k in sorted(segs))
        sys.exit(f"unknown BNS segment '{key}' (known: {known})")
    if seg["load"] is None:
        sys.exit(f"{key}: load address unresolved — the module makes too few "
                 f"internal calls to place it (see tools/bns_segments.json)")
    return {"key": key, "src": f"src/bns/{_src_layout()['bns_dirs'].get(off, off)}",
            "title": "Overlay module",
            "file": f"bns.{off}.bin", "disc_path": "KKIIDDZZ.BNS",
            "blurb": f"KKIIDDZZ.BNS module at file offset 0x{off}.",
            "load": seg["load"], "entry": seg["load"], "size": seg["size"],
            "bns_offset": int(off, 16), "words": seg["size"] // 4,
            "funcs": seg["funcs"], "funcs_exact": False, "grid": False,
            "status": f"load address {seg['confidence']}",
            "notes": "Carved out of KKIIDDZZ.BNS by `ape.py bns-carve`."}


def cmd_bns_carve(args):
    """Write orig/bns.<OFFSET>.bin: one module's bytes, trailing sector padding
    removed. A segment is header-less and loads at a known address, so on its
    own it is an ordinary image -- which is what lets the whole build path
    treat it as one."""
    img = image_by_key(args.image)
    if "bns_offset" not in img:
        sys.exit(f"bns-carve: {args.image} is not a KKIIDDZZ.BNS segment")
    container = ROOT / "orig" / image_by_key("bns")["file"]
    if not container.exists():
        sys.exit(f"bns-carve: {container.relative_to(ROOT)} is missing — run "
                 f"`ape.py extract-disc <image.bin> orig --all`")
    body = container.read_bytes()[img["bns_offset"]:img["bns_offset"] + img["size"]]
    out = ROOT / "orig" / img["file"]
    out.write_bytes(body)
    print(f"bns-carve: wrote orig/{img['file']} ({len(body):,} bytes, "
          f"loads at {img['load']})")


def _psyq_match_headerless(args, img, data, mods, names_path, link_path):
    """psyq-match for an image with no PS-EXE header (KKIIDDZZ.BNS): search
    file offsets rather than addresses, and let each placement solve its own
    load address before the relink proof judges it."""
    if args.region_only:
        sys.exit("psyq-match: --region-only is main-EXE only "
                 "(PSYQ_LIB_RANGE is a main-EXE address window)")
    index = _psyq_word_index(data)
    print(f"psyq-match: {len(mods)} SDK modules against {len(data)} "
          f"header-less bytes of {img['file']} — no load address, every "
          f"placement solves its own")

    accepted = {}
    for lib, mod, parts, sid, body, mask, syms in mods:
        # gp-relative relocations need $gp, which only a PS-EXE header carries,
        # so a module that uses one can never be proved here
        if any(sect == sid and rtype == 100 for sect, rtype, _o, _e in parts[4]):
            continue
        for off in _psyq_placements(body, mask, data, index):
            base = _psyq_self_base(parts, sid, data, off)
            if base is None:
                continue

            def word(va, _o=off, _b=base):
                return struct.unpack_from("<I", data, _o + (va - _b))[0]

            def half(va, _o=off, _b=base):
                return struct.unpack_from("<h", data, _o + (va - _b))[0]

            def raw(va, n, _o=off, _b=base):
                at = _o + (va - _b)
                return data[at:at + n] if 0 <= at <= len(data) - n else b""

            try:
                res = _psyq_try_relink(parts, sid, body, mask, base, {},
                                       word, half, raw, 0)
            except (struct.error, IndexError):
                continue               # the solved base runs off the file
            if res is not None:
                accepted[off] = (lib, mod, base, len(body), parts, sid,
                                 res[0], syms)

    # a link lays objects side by side, never nested: where a smaller object
    # ships the same routines as part of a bigger one (LIBPAD:WAITRC2 sits
    # inside LIBMCX:MCXMAIN), the bigger placement is the one that was linked
    taken, chosen = [], {}
    for off in sorted(accepted, key=lambda o: (-accepted[o][3], o)):
        size = accepted[off][3]
        if any(off < e and s < off + size for s, e in taken):
            continue
        taken.append((off, off + size))
        chosen[off] = accepted[off]

    segs = _bns_segments(data)

    def seg_of(off):
        for s, e in segs:
            if s <= off < e:
                return s
        return None

    names, link_out = {}, {}
    for off, (lib, mod, base, size, parts, sid, env, syms) in sorted(chosen.items()):
        sections = parts[0]
        values = {}
        for term, v in env.items():
            kind, tid = term
            values[f"{kind}:{sections[tid][0]}" if tid in sections
                   else f"{kind}:{tid}"] = v
        seg = seg_of(off)
        link_out[f"0x{off:06X}"] = {
            "lib": lib, "module": mod, "size": size,
            "vaddr": f"0x{base:08X}",
            "segment": f"0x{seg:06X}" if seg is not None else None,
            "segment_vaddr": f"0x{base - (off - seg):08X}"
                             if seg is not None else None,
            "values": values}
        at = {o for o, _ in syms}
        for o, nm in syms:
            names[off + o] = (nm, base + o, lib, mod, "module")
        for start in _psyq_func_starts(data, off, off + size):
            if start - off not in at:
                names.setdefault(start, (f"{lib}_{mod}_{start - off:X}",
                                         base + (start - off), lib, mod,
                                         "module-synth"))

    real = sum(1 for v in names.values() if v[4] == "module")
    if args.dry_run:
        side = link_path.with_suffix(".discovery.json")
        side.write_text(json.dumps(dict(sorted(link_out.items())), indent=1) + "\n")
        print(f"psyq-match: DRY RUN — live map untouched, findings in "
              f"{side.relative_to(ROOT)}")
    else:
        names_path.write_text(json.dumps(
            {f"0x{o:06X}": {"name": names[o][0], "vaddr": f"0x{names[o][1]:08X}",
                            "lib": names[o][2], "module": names[o][3],
                            "evidence": names[o][4]}
             for o in sorted(names)}, indent=1) + "\n")
        link_path.write_text(json.dumps(
            dict(sorted(link_out.items())), indent=1) + "\n")
        _psyq_restore_functions(link_path, names_path, *args.function_rows)
    print(f"psyq-match: {len(chosen)} modules relink byte-exact; "
          f"{len(names)} functions named ({real} SDK symbols, "
          f"{len(names) - real} statics)")
    # the point of the pass: each proof pins the load address of the segment
    # the module sits in, which is what blocks the image
    pinned = {}
    for info in link_out.values():
        if info["segment"] is not None:
            pinned.setdefault(info["segment"], set()).add(info["segment_vaddr"])
    for seg, addrs in sorted(pinned.items()):
        print(f"psyq-match: segment {seg} loads at {', '.join(sorted(addrs))}")
    if not args.dry_run:
        print(f"psyq-match: wrote {names_path.relative_to(ROOT)} and "
              f"{link_path.relative_to(ROOT)}")


# ==============================================================================
# usa-symbols: port the Archipelago randomiser's USA RAM map onto the PAL build
# ==============================================================================
# The randomiser (github.com/Thedragon005/Archipelago-Ape-Escape) targets "Ape
# Escape (USA)" and ships worlds/apeescape/RAMAddress.py -- ~880 named RAM
# addresses, base-stripped (0x0EC204 means 0x800EC204). They are DATA addresses
# only; the project's handful of code addresses were ported separately in 2026-08
# and live in tools/archipelago_pal.json.
#
# Porting them needs the PAL<-USA delta for DATA, which tools/pal_to_usa.json
# does not carry (it maps functions). The delta is not one constant: the two
# builds are the same size and mostly identical, but individual data objects
# moved by different amounts (+0x00, +0x08, +0x20, +0xC0, +0xE0 all occur, in
# interleaved address ranges). So it is measured rather than assumed:
#
#   for every function present in both builds, walk the two bodies in parallel
#   and pull out the addresses formed by each lui/%lo pair. The Nth data
#   reference in the PAL body is the same object as the Nth in the USA body, so
#   each pair is one directly observed (USA -> PAL) fact.
#
# 1,237 comparable functions yield ~2,100 such pairs with ZERO contradictions
# (no USA address ever maps to two different PAL addresses). An address that was
# not observed directly is ported only when the nearest observed pair below and
# above it agree on the delta and are close by -- i.e. it demonstrably sits
# inside one relocated object. Anything straddling a boundary is refused rather
# than guessed; that rejects ~15% of the map.
#
# The names themselves are third-party and UNVERIFIED. They are recorded as
# leads, exactly like the psyq-match tooltips, and the one function named from
# this source so far (Level_CountCaughtMonkeys_800975E4.c) carries a PROVISIONAL
# banner and a hand-written account of what its body demonstrably does.

_LOAD_STORE_OPS = {0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B,
                   0x31, 0x32, 0x39, 0x3A}


def _hi_lo_refs(text, base, start, size):
    """Addresses formed by lui+%lo inside [start, start+size), in order.

    Deliberately simple: track the last `lui` immediate per register and pair it
    with the next I-type instruction that uses that register as its base. It can
    mis-pair in principle, but both builds are walked with the SAME rule, so a
    mis-pairing produces the same index on both sides and still lines up."""
    out, hi = [], {}
    for off in range(start - base, min(start - base + size, len(text)), 4):
        w = struct.unpack_from("<I", text, off)[0]
        op = w >> 26
        if op == 0x0F:                                    # lui rt, imm
            hi[(w >> 16) & 0x1F] = w & 0xFFFF
        elif op == 0x09 or op in _LOAD_STORE_OPS:         # addiu / load / store
            rs = (w >> 21) & 0x1F
            if rs in hi:
                lo = w & 0xFFFF
                out.append(((hi[rs] << 16) + (lo - 0x10000 if lo >= 0x8000 else lo))
                           & 0xFFFFFFFF)
    return out


def _exe_text(path):
    data = Path(path).read_bytes()
    _pc, _gp, vaddr, size = psx_exe_geometry(data[:0x800])
    return data[0x800:0x800 + size], vaddr


def _usa_pal_data_pairs(usa_exe):
    """Directly observed (USA address -> PAL address) data facts."""
    pal_text, pal_base = _exe_text(ROOT / "orig" / image_by_key("main")["file"])
    usa_text, usa_base = _exe_text(usa_exe)
    mapping = {k: v for k, v in
               json.loads((ROOT / "tools" / "pal_to_usa.json").read_text()).items()
               if not k.startswith("_")}
    _lines, funcs, _ = parse_800()
    votes, compared = collections.defaultdict(collections.Counter), 0
    for name, usa_hex in mapping.items():
        f = funcs.get(name)
        if not f:
            continue
        size = f["end_off"] - f["start_off"]
        p = _hi_lo_refs(pal_text, pal_base, vram_of(f["start_off"]), size)
        u = _hi_lo_refs(usa_text, usa_base, int(usa_hex, 16), size)
        if not p or len(p) != len(u):
            continue          # the bodies diverge; nothing to line up
        compared += 1
        for pa, ua in zip(p, u):
            if 0x80010000 <= pa < 0x80200000 and 0x80010000 <= ua < 0x80200000:
                votes[ua][pa] += 1
    # ~2% of observed addresses get two different answers. That is this
    # function's own fault, not the builds': _hi_lo_refs does not clear its
    # per-register lui state at branches or calls, so in some bodies a %lo is
    # paired with a stale %hi and invents an address. A disagreement means the
    # extraction was unreliable THERE, so those addresses are dropped outright
    # rather than settled by majority -- the winning value would carry the same
    # doubt, and 2,000 trustworthy pairs are already far more than the port needs.
    pairs = {ua: v.most_common(1)[0][0] for ua, v in votes.items() if len(v) == 1}
    return pairs, compared, len(votes) - len(pairs)


def _parse_ram_map(path):
    """{label: USA address} out of the randomiser's RAMAddress.py. Parsed with
    ast, not imported: the file starts with a package-relative import."""
    import ast
    tree = ast.parse(Path(path).read_text())
    cls = next((n for n in tree.body
                if isinstance(n, ast.ClassDef) and n.name == "RAM"), None)
    if cls is None:
        sys.exit(f"usa-symbols: no `class RAM` in {path}")

    def const_int(n):
        return n.value if isinstance(n, ast.Constant) and isinstance(n.value, int) else None

    out = {}
    for stmt in cls.body:
        if not isinstance(stmt, ast.Assign) or len(stmt.targets) != 1:
            continue
        target = stmt.targets[0]
        if not isinstance(target, ast.Name):
            continue
        v = const_int(stmt.value)
        if v is not None:
            out[target.id] = v
        elif isinstance(stmt.value, ast.Dict):
            for k, val in zip(stmt.value.keys, stmt.value.values):
                vv = const_int(val)
                if vv is None:
                    continue
                kk = const_int(k)
                out[f"{target.id}[{kk if kk is not None else ast.unparse(k)}]"] = vv
    # PS1 RAM only: the file also holds bitmasks and small enum constants
    return {k: v | 0x80000000 for k, v in out.items() if 0x010000 <= v < 0x200000}


def cmd_usa_symbols(args):
    if IMAGE_KEY != "main":
        sys.exit("usa-symbols: the RAM map describes the main EXE only")
    usa_exe = Path(args.usa_exe)
    if not usa_exe.exists():
        sys.exit(f"usa-symbols: {usa_exe} not found — extract it first:\n"
                 f"  python3 tools/ape.py extract-disc "
                 f"'Ape Escape (USA)/Ape Escape (USA).bin' <outdir>")
    pairs, compared, dropped = _usa_pal_data_pairs(usa_exe)
    print(f"usa-symbols: {compared} functions comparable in both builds, "
          f"{len(pairs)} agreed data address pairs "
          f"({dropped} dropped as self-contradictory)")

    keys = sorted(pairs)
    def port(a):
        if a in pairs:
            return pairs[a], "observed"
        i = bisect.bisect_left(keys, a)
        if i == 0 or i >= len(keys):
            return None, "outside the observed range"
        lo, hi = keys[i - 1], keys[i]
        dlo, dhi = pairs[lo] - lo, pairs[hi] - hi
        if dlo != dhi:
            return None, "straddles a relocation boundary"
        if hi - lo > args.max_gap:
            return None, "nearest observations too far apart"
        return a + dlo, "bracketed"

    labels = _parse_ram_map(args.ram_map)
    out, refused = {}, collections.Counter()
    for label, usa in sorted(labels.items()):
        pal, why = port(usa)
        if pal is None:
            refused[why] += 1
            continue
        e = out.setdefault(f"0x{pal:08X}",
                           {"usa": f"0x{usa:08X}", "labels": [], "evidence": why})
        e["labels"].append(label)
    print(f"usa-symbols: ported {sum(len(e['labels']) for e in out.values())}"
          f"/{len(labels)} labels onto {len(out)} PAL addresses")
    for why, n in refused.most_common():
        print(f"  refused {n}: {why}")
    if args.dry_run:
        return
    path = ROOT / "tools" / "archipelago_ram.json"
    path.write_text(json.dumps({
        "_note": [
            "Archipelago randomiser RAM labels ported from the USA build onto",
            "PAL, by `ape.py usa-symbols`. Keys are PAL addresses.",
            "",
            "THE NAMES ARE THIRD-PARTY AND UNVERIFIED -- leads, not conclusions.",
            "The ADDRESS PORT is measured: each delta comes from lui/%lo pairs",
            "read out of both builds. ~2% of observed addresses came back with",
            "two different answers (the extractor's own imprecision) and were",
            "dropped, not voted on; an address nobody observed is ported only",
            "when the surviving observations on either side of it agree.",
            "",
            "evidence: 'observed' = this exact address was seen in both builds;",
            "'bracketed' = interpolated inside one relocated object.",
            "Source: github.com/Thedragon005/Archipelago-Ape-Escape,",
            "worlds/apeescape/RAMAddress.py (USA; see docs/setup_en.md).",
        ],
        **out,
    }, indent=1) + "\n")
    print(f"usa-symbols: wrote {path.relative_to(ROOT)}")


def cmd_psyq_match(args):
    """Identify the Psy-Q library region against the SDK's own .LIB objects
    and reconstruct the original link map. A module placement is accepted
    ONLY on a relink proof: after solving every unknown symbol/section base
    from the EXE's reloc sites, re-applying all relocations must reproduce
    the EXE bytes exactly. Ape Escape's libs match Psy-Q SDK 4.5. Writes
    tools/psyq_names.json (function names, grid tooltips) and
    tools/psyq_link.json (per-module link map: gen-link relinks these
    modules from the SDK objects at build time)."""
    libdir = Path(args.libs).expanduser()
    if not libdir.is_dir():
        sys.exit(f"psyq-match: {libdir} is not a directory (download Psy-Q "
                 "4.5's LIB dir — see docs/psyq.md)")
    img = image_by_key(args.image)
    exe_path = ROOT / "orig" / img["file"]
    if not exe_path.exists():
        sys.exit(f"psyq-match: orig/{img['file']} is missing — pull every image "
                 f"off the disc with `ape.py extract-disc <image.bin> orig`")
    exe = exe_path.read_bytes()
    names_path, link_path = psyq_paths(args.image)
    # per-function rows (psyq-funcs) are not this pass's to drop: kept aside
    # and put back after the rewrite unless a module now covers them
    args.function_rows = (_psyq_function_rows(link_path),
                          _psyq_function_rows(names_path))
    # KKIIDDZZ.BNS carries no PS-EXE header, so it has neither a load address
    # nor a $gp for the geometry below to read -- it gets its own pass, which
    # solves each placement's address out of the placement itself.
    if exe[:8] != b"PS-X EXE":
        return _psyq_match_headerless(args, img, exe, _psyq_modules(libdir),
                                      names_path, link_path)
    entry_pc, gp0, t_addr, t_size = psx_exe_geometry(exe)

    def exe_bytes(vaddr, n):
        off = 0x800 + (vaddr - t_addr)
        return exe[off:off + n] if 0 <= off <= len(exe) - n else b""

    def exe_word(vaddr):
        return struct.unpack_from("<I", exe, 0x800 + (vaddr - t_addr))[0]

    def exe_half(vaddr):
        return struct.unpack_from("<h", exe, 0x800 + (vaddr - t_addr))[0]

    # Every function the linker could have taken from a library, not just the
    # one contiguous run at PSYQ_LIB_RANGE. That window was where the libs
    # obviously clustered, but a linker is free to place library code anywhere,
    # and only ~8 of the SDK's 24 libraries turned up inside it — LIBSND,
    # LIBC/LIBC2, LIBMATH, LIBGS, LIBHMD and LIBSPU were simply never offered
    # to the matcher. Widening costs only search time: every placement still
    # has to survive the relink proof, so a coincidence cannot be accepted.
    # Functions already decompiled into src/ are excluded — a module must not
    # be relinked over hand-written C.
    #
    # That exclusion is a policy, not a safety property (the relink proof still
    # rejects coincidences either way), and it creates a blind spot: SDK code
    # that was hand-matched into C early can never be discovered, because the
    # matcher is not allowed to look at it. LIBGTE:SMP_00 sat that way for
    # weeks — 10 C files of hand-written GTE asm over a module that relinks
    # byte-exact. --include-matched lifts the exclusion for a discovery pass;
    # pair it with --dry-run so the live link map is not overwritten while you
    # decide which C files to retire.
    if args.image == "main":
        _, funcs, _ = parse_800()
        src_funcs = set() if args.include_matched else \
            {f"func_{a:08X}" for a in src_by_addr()}
        targets = sorted(vram_of(f["start_off"]) for nm, f in funcs.items()
                         if nm not in src_funcs
                         and (not args.region_only
                              or vram_of(f["start_off"]) in PSYQ_LIB_RANGE))
    else:
        # the overlays have no disassembly yet, so their candidate function
        # starts are scanned out of the code (see scan_func_starts)
        if args.region_only:
            sys.exit("psyq-match: --region-only is main-EXE only "
                     "(PSYQ_LIB_RANGE is a main-EXE address window)")
        targets = scan_func_starts(exe[0x800:0x800 + t_size], t_addr, entry_pc)
    mods = _psyq_modules(libdir)
    scope = "lib-region" if args.region_only else "candidate"
    print(f"psyq-match: {len(mods)} SDK modules, {len(targets)} {scope} functions")

    # two rounds, largest modules first: round 1 establishes exports and
    # solved data symbols, round 2 re-tries ambiguous thunks with the richer
    # cross-check table
    mods.sort(key=lambda m: -len(m[4]))
    targetset = set(targets)
    known_syms, accepted = {}, {}
    for _round in (1, 2):
        for lib, mod, parts, sid, body, mask, syms in mods:
            if (lib, mod) in accepted:
                continue
            # a symbol-bearing module anchors each exported/local symbol on a
            # function address; a symbol-less one (all-static .text) must start
            # on a function boundary, so try every lib-region function start
            anchors = ({t - off for t in targets for off, _ in syms} if syms
                       else set(targets))
            for hit in sorted(anchors):
                if hit % 4:
                    continue
                e = exe_bytes(hit, len(body))
                if len(e) != len(body) or not all(
                        x & m == b & m for x, b, m in zip(e, body, mask)):
                    continue
                res = _psyq_try_relink(parts, sid, body, mask, hit, known_syms,
                                       exe_word, exe_half, exe_bytes, gp0)
                if res is None:
                    continue
                env, free = res
                accepted[(lib, mod)] = (hit, len(body), parts, sid, env, syms)
                for off, nm in syms:
                    known_syms.setdefault(nm, hit + off)
                for t, nm in free.items():
                    known_syms.setdefault(nm, env[t])
                break

    # dedupe byte-identical objects shipped in two libs (LIBAPI/LIBCARD C112)
    by_range, link_out, names = {}, {}, {}
    for (lib, mod), (hit, size, parts, sid, env, syms) in sorted(accepted.items()):
        if (hit, size) in by_range:
            continue
        by_range[(hit, size)] = (lib, mod)
        sections, exports, locals_, imports, relocs = parts
        # store every solved term so gen-link can relink without the EXE
        values = {}
        for term, v in env.items():
            kind, tid = term
            key = (f"{kind}:{sections[tid][0]}" if tid in sections
                   else f"{kind}:{tid}")
            values[key] = v
        for num, nm in imports.items():
            if nm in known_syms:
                values[f"sym:{nm}"] = known_syms[nm]
        link_out[f"0x{hit:08X}"] = {
            "lib": lib, "module": mod, "size": size, "values": values}
        for off, nm in syms:
            names.setdefault(hit + off, (nm, lib, mod, "module"))
        for t in targets:
            if hit <= t < hit + size and t not in names:
                names[t] = (f"{lib}_{mod}_{t - hit:X}", lib, mod, "module-synth")

    named = [t for t in targets if t in names]
    real = [t for t in named if names[t][3] == "module"]
    if args.dry_run:
        # sidecar, never the live map: a discovery pass must not change the
        # build, but its results need to survive for analysis
        side = link_path.with_suffix(".discovery.json")
        link_out["__gp0__"] = gp0
        side.write_text(json.dumps(dict(sorted(link_out.items())), indent=1) + "\n")
        print(f"psyq-match: DRY RUN — live map untouched, findings in "
              f"{side.relative_to(ROOT)}")
    else:
        names_path.write_text(json.dumps(
            {f"0x{t:08X}": {"name": names[t][0], "lib": names[t][1],
                            "module": names[t][2], "evidence": names[t][3]}
             for t in sorted(named)}, indent=1) + "\n")
        link_out["__gp0__"] = gp0
        link_path.write_text(json.dumps(
            dict(sorted(link_out.items())), indent=1) + "\n")
        _psyq_restore_functions(link_path, names_path, *args.function_rows)
    print(f"psyq-match: {len(by_range)} modules relink byte-exact; "
          f"{len(named)}/{len(targets)} functions named "
          f"({len(real)} SDK symbols, {len(named) - len(real)} statics)")
    if not args.dry_run:
        print(f"psyq-match: wrote {names_path.relative_to(ROOT)} and "
              f"{link_path.relative_to(ROOT)}")

    # discovery pass: report modules that land on hand-written C, since those
    # are the ones costing real work — each is a C file that could be retired
    # in favour of a byte-exact SDK relink
    if args.include_matched and args.image == "main":
        have = {f"func_{a:08X}" for a in src_by_addr()}
        blocked = {}
        for addr, info in link_out.items():
            if not str(addr).startswith("0x"):
                continue
            lo = int(addr, 16)
            hits = sorted(n for n in have
                          if (addr_in_name(n) or 0) and lo <= addr_in_name(n) < lo + info["size"])
            if hits:
                blocked[f"{info['lib']}:{info['module']}"] = (addr, hits)
        print(f"\npsyq-match: {len(blocked)} relinkable module(s) sit on "
              f"hand-written C:")
        by_addr = src_by_addr()
        for mod, (addr, hits) in sorted(blocked.items()):
            print(f"  {mod:24s} at {addr}  blocked by {len(hits)} C file(s)")
            for h in hits:
                p = by_addr.get(addr_in_name(h))
                print(f"      {p.relative_to(ROOT) if p else f'src/{h}.c'}")
    missing = [t for t in targets if t not in names]
    if missing:
        print("psyq-match: unmatched: "
              + ", ".join(f"0x{t:08X}" for t in missing))


_JR_RA = struct.pack("<I", 0x03E00008)


def _psyq_function_rows(path):
    """{key: row} of the per-function rows (psyq-funcs) in a psyq_link or
    psyq_names file."""
    if not path.exists():
        return {}
    return {k: v for k, v in json.loads(path.read_text()).items()
            if k.startswith("0x") and (v.get("function")
                                       or v.get("evidence") == "function")}


def _psyq_restore_functions(link_path, names_path, old_link, old_names):
    """psyq-match rewrites both files from scratch; put the per-function rows
    back, except any that a module placement now covers (the module wins --
    it is the stronger proof and covers the function anyway)."""
    if not link_path.exists():
        return
    mods = [(int(v.get("vaddr", k), 16), int(v.get("vaddr", k), 16) + v["size"])
            for k, v in json.loads(link_path.read_text()).items()
            if k.startswith("0x") and not v.get("function")]
    for path, rows in ((link_path, old_link), (names_path, old_names)):
        if not rows or not path.exists():
            continue
        cur = json.loads(path.read_text())
        for k, v in rows.items():
            a = int(v.get("vaddr", k), 16)
            if not any(lo <= a < hi for lo, hi in mods):
                cur.setdefault(k, v)
        path.write_text(json.dumps(dict(sorted(cur.items())), indent=1) + "\n")


def _psyq_funcs_image(key, mods, index, args):
    """psyq-funcs for one image: every open function tried against every SDK
    function slice. Returns the placements found."""
    select_image(key)
    img = image_by_key(key)
    bns = key.startswith("bns.")
    data = (ROOT / "orig" / img["file"]).read_bytes()
    gp0 = None if bns else int(img.get("gp") or "0", 16)
    lines, funcs, _ = parse_800()
    src = src_by_addr()
    names_path, link_path = psyq_paths("bns" if bns else key)
    # this image's own earlier function rows are re-derived, not kept
    seg = f"0x{img['bns_offset']:06X}" if bns else None
    mine = {k for k, v in _psyq_function_rows(link_path).items()
            if not bns or v.get("segment") == seg}
    mine_addr = {int(json.loads(link_path.read_text())[k].get("vaddr", k), 16)
                 for k in mine}
    ext = [(lo, hi) for lo, hi in _sdk_extents(key) if lo not in mine_addr]
    known = {v["name"]: int(v.get("vaddr", a), 16)
             for a, v in _psyq_json(key, "names").items()
             if v.get("evidence") != "function"}
    starts = {vram_of(f["start_off"]) for f in funcs.values()}

    def at(va):
        return va - VRAM_BASE + FILE_BASE

    def word(va):
        return struct.unpack_from("<I", data, at(va))[0]

    def half(va):
        return struct.unpack_from("<h", data, at(va))[0]

    def raw(va, n):
        o = at(va)
        return data[o:o + n] if 0 <= o <= len(data) - n else b""

    found = []
    for n, f in sorted(funcs.items(), key=lambda kv: kv[1]["start_off"]):
        start = vram_of(f["start_off"])
        if addr_in_name(n) in src or any(lo <= start < hi for lo, hi in ext):
            continue
        b = data[f["start_off"]:f["end_off"]]
        sizes = [len(b)]
        trimmed = len(b)
        while trimmed >= 4 and b[trimmed - 4:trimmed] == b"\0\0\0\0":
            trimmed -= 4
        if trimmed != len(b):
            sizes.append(trimmed)       # alignment pad the object does not have
        hits = []
        for size in sizes:
            if size < 12:
                continue
            t = b[:size]
            cands = set()
            for k in range(0, size, 4):
                lst = index.get(t[k:k + 4], ())
                if len(lst) > 5000:
                    continue            # nop / jr $ra: anchors nothing
                cands.update((mi, o - k) for mi, o in lst if o >= k)
            for mi, o in sorted(cands):
                lib, mod, parts, sid, body, mask, syms = mods[mi]
                if o + size > len(body) or not all(
                        x & m == y & m for x, y, m in
                        zip(t, body[o:o + size], mask[o:o + size])):
                    continue
                symat = {so: nm for so, nm in syms}
                # it must BE a function in the object: its start, not a tail
                if not (o == 0 or o in symat or body[o - 8:o - 4] == _JR_RA):
                    continue
                try:
                    relocs = _psyq_func_relocs(parts, sid, o, size)
                except ValueError:
                    continue
                # too little link-invariant evidence -- except a reloc-free
                # named routine (a BIOS thunk like _96_remove is 3 words)
                if sum(1 for k in range(o, o + size, 4)
                       if mask[k:k + 4] == b"\xff\xff\xff\xff") < 4 and (
                           relocs or o not in symat):
                    continue
                uses_gp = any(r[0] == 100 for r in relocs)
                if uses_gp and gp0 is None:
                    continue            # no $gp without a PS-EXE header
                # one base per section first (the strong proof); then every
                # data target on its own, for a module laid out differently
                for split in (False, True):
                    rl = _psyq_func_relocs(parts, sid, o, size, split)
                    env = _psyq_func_solve(rl, body[o:o + size], start,
                                           {"sectbase:.text": start - o},
                                           word, half, raw, gp0 or 0)
                    if env is not None:
                        break
                if env is None:
                    continue
                # cross-checks: a named import must agree with where this
                # image's own SDK placements put that name; a static neighbour
                # that is CALLED must land on one of the image's function
                # starts, and one whose address is taken (a callback, which
                # the disassembly may have merged into its predecessor) must
                # at least be a word inside the image
                if any(k.startswith("sym:") and k[4:] in known
                       and known[k[4:]] != v for k, v in env.items()):
                    continue
                called = {k for r in rl if r[0] == 74 for k in r[3]}
                if any(k.startswith("text+") and (
                        v not in starts if k in called else
                        v % 4 or not VRAM_BASE <= v < IMAGE_END)
                       for k, v in env.items()):
                    continue
                hits.append((0 if o in symat else 1, lib, mod, o, size,
                             symat.get(o), len(body), env, uses_gp, split))
            if hits:
                break
        if not hits:
            continue
        hits.sort(key=lambda h: (h[9],) + h[:4])   # strong proofs first
        _r, lib, mod, o, size, nm, msize, env, uses_gp, split = hits[0]
        if len(env) == 1 and len({h[5] for h in hits}) > 1:
            continue        # reloc-free and shared by differently-named routines
        alts = len({(h[1], h[2], h[3]) for h in hits}) - 1
        found.append((start, lib, mod, o, nm, size, msize, env, uses_gp, alts,
                      split))

    print(f"psyq-funcs: {key}: {len(found)} open function(s) are whole SDK "
          f"functions")
    for start, lib, mod, o, nm, size, msize, env, uses_gp, alts, split in found:
        print(f"  0x{start:08X}  {lib}:{mod}+0x{o:X}  {nm or '(static)'}  "
              f"{size} bytes" + ("  [per-target data]" if split else "")
              + (f"  ({alts} identical alternative(s))" if alts else ""))
    if args.dry_run:
        return found

    link = json.loads(link_path.read_text()) if link_path.exists() else {}
    names = json.loads(names_path.read_text()) if names_path.exists() else {}
    for k in mine:
        link.pop(k, None)
        if names.get(k, {}).get("evidence") == "function":
            names.pop(k)
    for start, lib, mod, o, nm, size, msize, env, uses_gp, alts, split in found:
        label = nm or f"{lib}_{mod}_{o:X}"
        row = {"lib": lib, "module": mod, "size": size,
               "function": {"offset": o, "module_size": msize, "name": label},
               "values": dict(sorted(env.items()))}
        if split:
            row["function"]["split"] = True
        if uses_gp:
            row["gp0"] = gp0
        name = {"name": label, "lib": lib, "module": mod,
                "evidence": "function"}
        if bns:
            k = f"0x{img['bns_offset'] + (start - VRAM_BASE):06X}"
            row.update({"vaddr": f"0x{start:08X}", "segment": seg,
                        "segment_vaddr": f"0x{VRAM_BASE:08X}"})
            name = {"name": label, "vaddr": f"0x{start:08X}", "lib": lib,
                    "module": mod, "evidence": "function"}
        else:
            k = f"0x{start:08X}"
        link[k] = row
        names[k] = name
    link_path.write_text(json.dumps(dict(sorted(link.items())), indent=1) + "\n")
    names_path.write_text(json.dumps(dict(sorted(names.items())), indent=1) + "\n")
    return found


def cmd_psyq_funcs(args):
    """Per-FUNCTION Psy-Q linking: find open functions that are byte-identical
    (relocations re-applied) to one function of an SDK object, and record them
    in the image's psyq_link file as function rows, which gen-link relinks
    from the SDK object exactly like whole modules. This covers SDK code whose
    MODULE the whole-module matcher cannot place because the image lays it out
    differently from every SDK build on hand."""
    libdir = Path(args.libs).expanduser()
    if not libdir.is_dir():
        sys.exit(f"psyq-funcs: {libdir} is not a directory")
    mods = _psyq_modules(libdir)
    index = {}
    for mi, (_l, _m, _p, _s, body, mask, _y) in enumerate(mods):
        for k in range(0, len(body) - 3, 4):
            if mask[k:k + 4] == b"\xff\xff\xff\xff":
                index.setdefault(body[k:k + 4], []).append((mi, k))
    keys = []
    for key in args.image or ["all"]:
        if key == "all":
            keys += [i["key"] for i in images() if i["key"] != "bns"]
            keys += _segment_keys(image_by_key("bns"))
        elif key == "bns":
            keys += _segment_keys(image_by_key("bns"))
        else:
            keys.append(key)
    saved, total = IMAGE_KEY, 0
    for key in keys:
        total += len(_psyq_funcs_image(key, mods, index, args))
    select_image(saved)
    print(f"psyq-funcs: {total} function(s) across {len(keys)} image(s)"
          + (" (dry run, nothing written)" if args.dry_run else ""))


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
    # Same tell, hazard-free. The rule above needs a load-hazard nop between
    # `lw $ra` and the jr; when a callee-saved restore covers that delay
    # instead, the shape never appears and the rule stays silent. The general
    # form of the tell is simply: the frame spills a callee-saved register AND
    # the jr delay slot holds the $sp restore.
    #
    # Not a corpus statistic -- a compiler-behaviour probe. Compiling 120
    # matched units with cc1 2.7.2 -O2 -G8 produced 41 spilling frames, and it
    # filled the return slot with the $sp restore in NONE of them; it restores
    # $sp before the jr and leaves the slot to a nop or a value computation.
    # (The matched 2.7.2 corpus cannot answer this on its own: all 135 of them
    # are leaf functions, median 6 instructions, and not one spills anything.
    # A discriminator validated only against that corpus is untested on every
    # shape a spilling frame can take -- which is how this gap survived.)
    # 2.7.2 does fill the slot in a frame that spills NOTHING (8 matched cases,
    # e.g. `andi $v0`), so the spill is the load-bearing half of the test.
    #
    # Fires on 312 matched split-camp functions and none of the 135 macro-camp
    # ones. Redundant on the main EXE -- all 312 also trip an address
    # fingerprint -- which is why it went unseen: it only decides functions too
    # small to touch a global, i.e. the overlays' cheap tail and the main EXE's
    # released skips.
    spills = re.search(r"\bsw\s+\$(?:s[0-7]|fp|s8), 0x\w+\(\$sp\)", text) or \
        re.search(r"\blw\s+\$(?:s[0-7]|fp|s8), 0x\w+\(\$sp\)", text)
    if spills and re.search(r"\bjr\s+\$ra\s*\n"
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
        indexed = set()     # of those, the ones formed as base+index at runtime
        for op2, rest2 in lines[i + 1:]:
            # reads happen before the destination is written, so score the
            # offset access first — a load may deref AND redefine in one line
            if any(re.search(rf"0x[1-9a-fA-F][0-9a-fA-F]*\(\${r}\)", rest2) for r in derived):
                offset_use = True
            # a base+index register is already proof on its own: 2.7.2 reaches an
            # indexed global through the $at macro and never materialises the base
            # into an allocated register, so ANY dereference counts here — including
            # offset 0, which the nonzero test above misses (func_80097710)
            if any(re.search(rf"\(\${r}\)", rest2) for r in indexed):
                offset_use = True
            if op2 not in _NO_DEST_OPS and re.match(rf"\${base},", rest2):
                am = re.match(rf"\${base}, \${base}, \$(\w+)$", rest2)
                if op2 == "addu" and am and am.group(1) in const_regs:
                    pass  # constant-extended base (offset > 0x7FFF) — address still constant
                elif f"${base}" in rest2.split(", ")[1:]:
                    redefined = True  # self-arithmetic: a live pointer var (loops), 2.7.2's la
                    break
                else:
                    # unrelated overwrite ends the BASE's lifetime, but a
                    # pointer already derived from it (base+index) can still be
                    # live and carry the offset accesses that prove the camp —
                    # the compiler reuses the exhausted base as a scratch
                    # destination (func_80084C44: lbu $v1 after $v0 = $v1+idx)
                    derived.discard(base)
                    if not derived:
                        break
            elif op2 in ("ori", "addiu") and re.match(r"\$\w+, \$zero, ", rest2):
                const_regs.add(rest2.split(",")[0].lstrip("$"))
            elif op2 == "lui" and re.match(r"\$\w+, (?!%hi)", rest2):
                const_regs.add(rest2.split(",")[0].lstrip("$"))
            elif op2 in ("addu", "add", "move") and (dm := re.match(r"\$(\w+), (.*)$", rest2)) \
                    and any(f"${r}" in dm.group(2).split(", ") for r in derived):
                derived.add(dm.group(1))  # 2.7.2 uses the $at macro for indexed access;
                                          # allocated-reg base+index is split codegen
                if op2 in ("addu", "add"):
                    indexed.add(dm.group(1))
            elif op2 not in _NO_DEST_OPS and (wm := re.match(r"\$(\w+),", rest2)):
                const_regs.discard(wm.group(1))
                derived.discard(wm.group(1))
        if offset_use and not redefined:
            return True
    # Fourth form: a constant addend applied as its own instruction right after
    # the address is formed —
    #     addiu $r, $r, %lo(sym)
    #     addiu $r, $r, 0x1C
    # GCC 2.7.2 builds the address with the assembler's `la` macro, which folds
    # a constant addend straight into the relocation (`la $r, sym+0x1C`), so it
    # cannot emit the separate add; only the split-address compiler does. This
    # is the clear-loop idiom (`p = &global; p += k; do {...} while (--n >= 0);`)
    # and it needs no offset_use test — the split add alone is the tell. Nine
    # functions were misrouted here and matched only by wedging an empty
    # `__asm__("" : "=r"(p) : "0"(p))` barrier in to stop 2.7.2 folding.
    for i, (op, rest) in enumerate(lines[:-1]):
        if op != "addiu":
            continue
        m = re.match(r"\$(\w+), \$(\w+), %lo\(", rest)
        if not m or m.group(1) != m.group(2) or m.group(1) == "at":
            continue
        nop2, nrest = lines[i + 1]
        if nop2 == "addiu" and re.match(
                rf"\${m.group(1)}, \${m.group(1)}, -?(?:0x)?[0-9A-Fa-f]+$", nrest):
            return True
    # Fifth form: the %lo add lands in a DIFFERENT register than the %hi —
    #     lui   $v1, %hi(sym)
    #     addiu $v0, $v1, %lo(sym)
    #     lw    $v1, %lo(sym)($v1)
    # 2.7.2 only reaches a global through the assembler's `la` macro, which
    # expands on a single register (lui $r,%hi / addiu $r,$r,%lo). Splitting the
    # pair across two registers — keeping the %hi half live so a load can reuse
    # it — is only the split-address compiler. func_8008C4BC was matched from
    # 2.7.2 by writing this shape out by hand in an __asm__ block.
    if any(m.group(1) != m.group(2) and "at" not in (m.group(1), m.group(2))
           for m in re.finditer(r"\baddiu\s+\$(\w+), \$(\w+), %lo\(", text)):
        return True
    # Sixth form: two or more non-save instructions scheduled between the stack
    # adjust and the `sw $ra` spill. 2.7.2 spills first and computes after; it
    # will slip at most ONE instruction in front (a register copy of an
    # argument). Measured across the 146 matched 2.7.2 functions: 145 hoist
    # nothing, func_80091DD8 hoists exactly one, none hoist two. The split
    # compiler happily hoists whole argument expressions (func_80087D3C:
    # xori + sll before the spill).
    #
    # Unlike the forms above this is a scheduling *tendency*, not something
    # 2.7.2 structurally cannot emit, so the threshold is empirical — the
    # one-instruction case is a real 2.7.2 shape and must stay out of the net.
    # If a 2.7.2 pick ever turns out to need this, tighten the threshold rather
    # than deleting the rule.
    lines2 = re.findall(r"^\s*/\* \w+ \w+ \w+ \*/\s+(\w+)\s*(.*)$", text, re.M)
    for i, (op, rest) in enumerate(lines2):
        if op != "addiu" or not re.match(r"\$sp, \$sp, -", rest):
            continue
        hoisted = 0
        for op2, rest2 in lines2[i + 1:]:
            if op2 == "sw" and rest2.startswith("$ra,"):
                if hoisted >= 2:
                    return True
                break
            if op2 == "sw" or op2 == "nop":
                continue  # other register saves are part of the prologue
            hoisted += 1
        break
    # GNU-as div break traps: the assembler's div/divu macro emits a
    # divide-by-zero check (bnez divisor / nop / break 7) and, for signed div,
    # an $at-based -1/0x8000 overflow check ending in break 6. maspsx
    # --aspsx-version=2.79 expands div trap-less; --expand-div (passed only
    # for an `expand_div` pin) adds a register-reuse nop after the final mflo
    # that main's originals lack, so no pipeline reproduces this shape there —
    # proven on func_800A0BEC (see its header comment). mini3's 80104410 DOES
    # carry that nop and matches under the pin (2026-09-23). func_800A0BEC is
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


_JTBL_TARGETS = {}


def _jtbl_targets():
    """{table address: [target addresses]} for every dlabel jtbl_ in the dump.

    Parsed once per image. Entries are a mix of raw words (0x800104E0) and
    symbol names (func_80036C40) depending on what spimdisasm resolved.
    """
    key = (IMAGE_KEY, str(ASM_DUMP))
    if key in _JTBL_TARGETS:
        return _JTBL_TARGETS[key]
    out, cur = {}, None
    for line in ASM_DUMP.read_text().splitlines():
        if line.startswith("dlabel jtbl_"):
            cur = addr_in_name(line.split()[1])
            out[cur] = []
            continue
        if cur is None:
            continue
        m = re.match(r"\s*/\* \w+ [0-9A-Fa-f]{8} [0-9A-Fa-f]{8} \*/\s*\.word\s+(\S+)", line)
        if m:
            tok = m.group(1)
            try:
                v = int(tok, 16) if tok.startswith("0x") else (addr_in_name(tok) or 0)
            except ValueError:
                v = 0
            out[cur].append(v)
        elif line.strip():
            cur = None
    _JTBL_TARGETS[key] = out
    return out


def _jtbl_case_count(text, tbl_hex):
    """How many entries the dispatch says a table has: the `sltiu $x, $i, N`
    that range-checks the index. Which `sltiu` belongs to which table cannot be
    read off proximity -- the scheduler puts the table's `lui` wherever it likes
    and a function may hold several bounds and several tables -- so it is walked
    back through the dispatch's registers:

        addiu $T, $v0, %lo(jtbl_X)  ->  addu $S, $S, $T  ->  sll $S, $I, 2
                                                         ->  sltiu $x, $I, N

    None when any link is missing."""
    ops = []
    for line in text.splitlines():
        m = re.match(r"\s*(?:/\*.*?\*/)?\s*(\w+)\s+(.*)", line)
        ops.append((m.group(1), m.group(2)) if m else ("", line))
    def regs(o):
        return re.findall(r"\$(\w+)", o)

    i = next((k for k, (_, o) in enumerate(ops) if f"%lo(jtbl_{tbl_hex})" in o), None)
    if i is None:
        return None
    tbl = regs(ops[i][1])[0]
    j = next((k for k in range(i + 1, len(ops))
              if ops[k][0] == "addu" and tbl in regs(ops[k][1])[1:]), None)
    if j is None:
        return None
    scaled = regs(ops[j][1])[1] if regs(ops[j][1])[2] == tbl else regs(ops[j][1])[2]
    k = next((n for n in range(j - 1, -1, -1)
              if ops[n][0] == "sll" and regs(ops[n][1])[0] == scaled
              and ops[n][1].rstrip().endswith("2")), None)
    if k is None:
        return None
    idx = regs(ops[k][1])[1]
    b = next((n for n in range(k, -1, -1)
              if ops[n][0] == "sltiu" and regs(ops[n][1])[1] == idx), None)
    if b is None:
        return None
    m = re.search(r",\s*(0x[0-9A-Fa-f]+|\d+)\s*$", ops[b][1])
    return int(m.group(1), 0) if m else None


def _jtbl_self_contained(name, text, insn_lines):
    """True when every entry of every table this function references lands
    inside the function itself. A table pointing past the end means the
    disassembler split one real function into several func_ symbols.

    Where the table STOPS the dump does not say -- a dlabel runs to the next
    label, so the last entries can be the zero word the original `.align 3`
    left behind, or, with no label in between, whatever data follows. Those are
    not entries, so the table is read up to the first word that is not a target
    inside the function (gen-link cuts its `.rodata.<fn>` at exactly the same
    place).

    That cut alone is not enough: the dump can also stop a table SHORT, when
    spimdisasm labelled something in the middle of it, and a truncated table's
    surviving head is trivially "self-contained". The dispatch says how many
    entries there really are -- `sltiu $v0, $v1, N` guards the jump -- so a
    table is only usable when the dump holds all N of them and every one lands
    inside the function. `func_80036BF0` is the case that needs it: 8 cases, a
    dump that ends after 1, and the other 7 arms in the sibling `func_` symbol
    spimdisasm split the real function into.
    """
    addrs = [int(m, 16) for m in
             re.findall(r"^\s*/\* \w+ ([0-9A-Fa-f]{8}) ", "\n".join(insn_lines), re.M)]
    if not addrs:
        return False
    lo, hi = addrs[0], addrs[-1] + 4
    tables = _jtbl_targets()
    for h in {t for t in re.findall(r"\bjtbl_([0-9A-Fa-f]{8})\b", text)}:
        entries = tables.get(int(h, 16))
        if not entries:
            return False
        inside = [lo <= v < hi for v in entries]
        cut = inside.index(False) if False in inside else len(inside)
        if cut == 0 or any(inside[cut:]):
            return False
        n = _jtbl_case_count(text, h)
        if n is not None and cut < n:
            return False
    return True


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
    for s in sorted(funcs_asm_dir().glob("*.s")):
        if s.stem in skip:
            continue
        text = s.read_text()
        insn_lines = re.findall(r"^\s*/\* [0-9A-F].*", text, re.M)
        insns = len(insn_lines)
        if insns < 2 or "alabel D_" in text:
            continue  # alabel D_ inside a body = data disassembled as code
        if "jtbl_" in text and not _jtbl_self_contained(s.stem, text, insn_lines):
            continue  # the table points outside this function: spimdisasm broke
                      # the real function into sibling func_ symbols, so no
                      # single C unit can reproduce it (func_80036BF0 and three
                      # others). Self-contained tables ARE supported -- gen-link
                      # places .rodata.<fn> at the table's address.
        if not re.search(r"\b(?:jr|j|b)\s", insn_lines[-2]):
            continue  # a real function's last two instructions are an exit
                      # (jr $ra, or an unconditional j/b loop or tail jump)
                      # plus its delay slot; anything else falls through the
                      # end — a fragment from a bad split (func_8007D590 =
                      # the first 7 insns of func_8007D5AC's prologue) that
                      # only an asm transcription could ever "match"
        flagged = [l for l in text.splitlines() if "handwritten instruction" in l]
        if flagged and not all(COP2_MOVE.search(l) for l in flagged):
            continue  # non-compiler opcodes: data-as-code (trig tables) or hand asm;
                      # either way GCC can never match it, and Claude "matches" these
                      # by dumping raw .word blobs in asm() (func_800ABFD0, 2026-07-13).
                      # COP2 data moves are the exception and do NOT disqualify:
                      # spimdisasm flags mfc2/mtc2/cfc2/ctc2/lwc2/swc2 as handwritten,
                      # but they are exactly what the Psy-Q GTE inline macros in
                      # include/inline_n.h expand to, so they are ordinary compiler
                      # output — func_8001FBB8 (gte_ldv0/gte_rtps) and func_80020AA8
                      # are matched, in C, and full of them. Blanket-skipping the
                      # marker cost 98 functions / 29,841 instructions, the largest
                      # blocked bucket on the disc (audited 2026-09-08). A function
                      # mixing COP2 with any other flagged opcode is still skipped.
        targets = re.findall(r"\bj(?:al)?\s+\w*_([0-9A-Fa-f]{8})\b", text)
        if any(not 0x80000000 <= int(t, 16) < 0x80200000 for t in targets):
            continue  # jump targets outside PS1 RAM: a data table whose words all
                      # decode as valid j instructions, so no handwritten-instruction
                      # marker to catch it (func_800AA1E0's fake .reloc "match")
        if re.search(r"\bjr\s+\$t\d", text) or re.search(r"\b(mtc0|mfc0|rfe)\b", text):
            continue
        if (addr_in_name(s.stem) or 0) in PSYQ_LIB_RANGE:
            continue
        # both codegen camps are buildable now (cc-config routes each function
        # to its compiler), but constant-address access is still the fiddliest
        # thing to get right, so pure-computation functions go first
        risky = 1 if re.search(r"%hi\(|%lo\(| & 0xFFFF\)|\$gp\b", text) else 0
        picks.append((risky, insns, s.stem))
    picks.sort()
    if scores:
        # stable sort: equal scores keep the (risky, insns) order from above;
        # names the db somehow lacks score 2.0 and sink below every real 0-1
        picks.sort(key=lambda t: scores.get(t[2], 2.0))
    return [name for _, _, name in picks[:count]]


# ---- the skip-list, keyed by image ------------------------------------------
# KKIIDDZZ.BNS modules share address slots (disc-layout note: 0x80136000 is the
# load address of at least two of them), so `func_8013D000` names 26 DIFFERENT
# functions across 26 segments. A flat, name-keyed skip-list therefore blocked
# 25 of them the first time any one of them failed: 96 names / 242 (image,name)
# pairs were sitting on the list on 2026-09-03, of which at most 96 had ever
# been tried. Entries are `<image>:<name>`; a bare name is a pre-2026-09-03
# entry that could not be attributed and still applies everywhere (it is in no
# funcs dir, so it can never be picked anyway).

SKIP_FILE = ROOT / "mizuchi-out" / "skip.json"


def _skip_raw():
    return json.loads(SKIP_FILE.read_text()).get("failed", []) if SKIP_FILE.exists() else []


def _skip_for_image(raw, key):
    """The bare names _pick_functions must skip when working on image `key`."""
    pre = key + ":"
    return {e[len(pre):] for e in raw if e.startswith(pre)} | {e for e in raw if ":" not in e}


def _migrate_skip(raw):
    """Attribute legacy bare entries to the image that earned them, where that
    is knowable. A name living in exactly one image's funcs dir can only have
    failed there; one living in several with different bodies is ambiguous and
    is RELEASED, because at most one of those instances was ever attempted and
    keeping it costs every other segment a function it never tried. Returns the
    new raw list, or None when there is nothing to migrate."""
    legacy = [e for e in raw if ":" not in e]
    if not legacy:
        return None
    saved = IMAGE_KEY
    owners = {}
    try:
        for img in _batchable_image_keys():
            select_image(img)
            d = funcs_asm_dir()
            if not d.exists():
                continue
            for f in d.glob("*.s"):
                owners.setdefault(f.stem, {})[img] = hashlib.sha1(f.read_bytes()).hexdigest()
    finally:
        select_image(saved)
    out = [e for e in raw if ":" in e]
    attributed = released = orphan = 0
    for name in legacy:
        where = owners.get(name, {})
        if not where:
            out.append(name)          # in no pool: harmless wherever it lands
            orphan += 1
        elif len(set(where.values())) == 1:
            out.extend(f"{img}:{name}" for img in where)   # same code everywhere
            attributed += 1
        else:
            released += 1             # ambiguous: cannot say which one failed
    print(f"skip-list: migrated to per-image keys — {attributed} attributed, "
          f"{released} released as ambiguous, {orphan} kept as legacy")
    return sorted(set(out))


def _batchable_image_keys():
    """Every image the picker can draw from: the whole-file images plus the
    carved BNS segments whose load address is resolved."""
    keys = [i["key"] for i in images() if i["key"] != "bns"]
    segs = json.loads((ROOT / "tools" / "bns_segments.json").read_text())["segments"] \
        if (ROOT / "tools" / "bns_segments.json").exists() else {}
    for off, seg in segs.items():
        if seg.get("load"):
            keys.append(f"bns.{off[2:]}")
    return keys


REFUSAL_MARKER = "appears to violate our Usage Policy"


def _attempt_outcomes(names, results_paths):
    """Classify each of names in the given run-results files as dead, refused,
    or genuinely attempted.

    dead: every Claude attempt failed as a process error before emitting any
    code (usage-limit exits and the like), or the function never made it into a
    results file at all. Dead picks were never genuinely tried, so they must
    stay off the skip-list — on 2026-07-13 nine rate-limited rounds burned 163
    easiest-first picks that way.

    refused: every attempt came back as an API Usage Policy refusal, with no
    usage-limit error for that function. Unlike a limit or a process death this
    is deterministic — the same prompt is refused every time — so keeping it off
    the skip-list makes the picker re-draw it forever. func_80055DE0 did exactly
    that for five consecutive rounds on 2026-08-08, burning a pick slot each
    round. Refused picks are therefore treated as genuine failures and DO get
    skip-listed; `--retry-failed` reconsiders them if the cause is ever fixed.

    Also reports whether an explicit usage-limit error was seen anywhere."""
    dead, refused, limit_hit, seen = set(), set(), False, set()
    for path in results_paths:
        for res in json.loads(path.read_text()).get("results", []):
            n = res.get("functionName")
            if n not in names:
                continue
            seen.add(n)
            genuine = fn_refused = fn_limit = False
            for att in res.get("attempts", []):
                for p in att.get("pluginResults", []):
                    if p.get("pluginId") != "claude-runner":
                        continue
                    if p.get("status") == "success" or (p.get("data") or {}).get("generatedCode"):
                        genuine = True
                        continue
                    blob = json.dumps(p.get("sections", []))
                    if "hit your limit" in blob:
                        limit_hit = fn_limit = True
                    elif REFUSAL_MARKER in blob:
                        fn_refused = True
            if genuine:
                continue
            # a limit anywhere in this function's attempts wins: it may have cut
            # the run short before a real try, so keep the pick eligible
            if fn_refused and not fn_limit:
                refused.add(n)
            else:
                dead.add(n)
    return dead | (set(names) - seen), refused, limit_hit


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


def _image_subs():
    """mizuchi.yaml path rewrites for a non-main $APE_IMAGE.

    mizuchi.yaml names the main EXE's paths throughout. Every one of these has
    to move or the pipeline silently works on the wrong image:

    * mapFilePath / nonMatchingAsmFolders -- otherwise the picker draws MINI3
      functions while the Atlas and objdiff hold the main EXE's, which is how
      the first MINI3 smoke test died ("our own atlas does not know
      func_80107628").
    * verifyBuildScript -- the important one. Left as `bash build.sh`, a MINI3
      match is "proved" by rebuilding SCES_015.64, a binary the match does not
      touch, so EVERY attempt verifies and lands as a fake match.

    mapFilePath is spelled out from the image key rather than taken from BUILD:
    $APE_BUILD is unset in the batch process, so BUILD is still ./build and the
    substitution would rewrite the path to itself -- and because it still
    matched once, the exactly-one-match guard below would not have caught it."""
    # excludeFromScan -- Mizuchi's C scan walks every src/ directory whatever
    # $APE_IMAGE says, but it resolves each name through THIS image's map. The
    # overlays all load at 0x80100000 and a function is named for its address,
    # so one image's synthesized symbol shadows another's real function:
    # indexing under mini1 found src/minigames/specter_boxing/func_80128098.c, resolved the name
    # against build/mini1/mizuchi.map (where gen-undefined had synthesized a
    # bare symbol at that address, no object behind it) and died with
    # 'Symbol "func_80128098" not found in object file', which stales
    # mizuchi-db.json and aborts the batch at the atlas guard. Scope the scan
    # the way src_files() already scopes the build.
    #
    # THE MAIN EXE NEEDS THIS ENTRY TOO (2026-09-02). It used to be exempt
    # because 0x80010000-0x800B5000 overlaps no overlay address, so nothing can
    # SHADOW its symbols -- true, and irrelevant to the way it actually broke.
    # Once the BNS sweeps filled src/bns/ with C, indexing under main walked
    # those files and died with 'Could not resolve object file path' for 55 of
    # them: they build into build/bns.<seg>/obj, which main's build never
    # produces. That aborts index-codebase, leaves mizuchi-db.json stale, and
    # the batch then runs with NO atlas -- every pick scored '-' and the round
    # returned 0/20 that read exactly like an exhausted pool. Shadowing is one
    # failure mode of an unscoped scan; a missing object is another.
    # `include` is excluded for every image: a `static __inline__` helper in a
    # header is a function the scan will try to resolve, and it has no object of
    # its own -- `dist2d (include/mini2_inline.h): Unknown file magic`. Moving
    # such a helper OUT of its .c does not hide it (that only changes the error
    # from `Symbol "dist2d" not found in object file`), so the directory has to
    # be excluded outright. Headers define no image function; nothing is lost.
    others = sorted({i["src"] for i in images() if i["src"] != image_by_key(IMAGE_KEY)["src"]})
    excl = "".join(f"\n    - {d}" for d in others + ["include"])
    scope = (r"(?m)^(  excludeFromScan:\n    - tools)$", rf"\1{excl}")
    if IMAGE_KEY == "main":
        return [scope]
    return [
        (r"(?m)^(  mapFilePath:).*$", rf"\1 build/{IMAGE_KEY}/mizuchi.map"),
        (r"(?m)^(    - asm/funcs)$", rf"\1.{IMAGE_KEY}"),
        (r"(?m)^(      cd \"\{\{worktreePath\}\}\" && bash build\.sh)$",
         rf"\1 {IMAGE_KEY}"),
        scope,
    ]


def _apply_subs(text, subs, who):
    for pat, repl in subs:
        text, n = re.subn(pat, repl, text)
        if n != 1:
            sys.exit(f"{who}: expected exactly one match for {pat!r} "
                     f"in mizuchi.yaml, found {n} — update _job_config")
    return text


def _base_config():
    """The config for whole-project steps (index-codebase, atlas): a
    path-rewritten copy of mizuchi.yaml, per image. The main EXE gets one too --
    it needs the same excludeFromScan scoping as the overlays, see _image_subs."""
    cfg = ROOT / f".mizuchi-image-{IMAGE_KEY}.yaml"
    cfg.write_text(_apply_subs((ROOT / "mizuchi.yaml").read_text(),
                               _image_subs(), "mizuchi-batch"))
    return str(cfg)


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
    subs += _image_subs()
    if retries is not None:
        subs.append((r"(?m)^(  maxRetries:).*$", rf"\1 {retries}"))
    text = _apply_subs(text, subs, "mizuchi-batch")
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


def _src_dir_to_image():
    """src/ directory -> image key, for every image including BNS segments."""
    out = {img["src"]: img["key"] for img in images()}
    if BNS_SEGMENTS.exists():
        for off, seg in json.loads(BNS_SEGMENTS.read_text())["segments"].items():
            if seg["load"]:
                key = f"bns.{off[2:]}"
                out[bns_segment_image(key)["src"]] = key
    return out


def _image_of_src_path(rel):
    """Which image owns a repo-relative path, by longest matching src/
    directory -- src/bns/000000_cutscene belongs to bns.000000, not to the bns
    container that also matches. Returns None for anything outside src/."""
    best = None
    for d, key in _src_dir_to_image().items():
        if (rel == d or rel.startswith(d + "/")) and (best is None or len(d) > len(best[0])):
            best = (d, key)
    if best is None and rel.startswith("src/") and "/" not in rel[4:]:
        return "main"      # loose unit from a worktree cut before the per-image
                           # split; src_files() still builds those into main
    return best[1] if best else None


# Where a src/ file belongs, for `src-layout`. Paths an image used before a move
# are still recognised, so a renamed directory is found and moved too.
_LEGACY_SRC_DIRS = {"src/minigames/ski_kidz_racing": "mini1", "src/minigames/specter_boxing": "mini2", "src/minigames/banana": "mini3"}
_BNS_DIR_RE = re.compile(r"^src/bns/([0-9A-F]{6})(?:_[a-z0-9_]+)?$")


def _src_owner(rel_dir):
    """(image key, image root) for a repo-relative directory under src/, or None."""
    parts = rel_dir.split("/")
    for n in range(len(parts), 1, -1):
        d = "/".join(parts[:n])
        m = _BNS_DIR_RE.match(d)
        if m:
            return f"bns.{m.group(1)}", d
        for img in images():
            if img["key"] != "bns" and img["src"] == d:
                return img["key"], d
        if d in _LEGACY_SRC_DIRS:
            return _LEGACY_SRC_DIRS[d], d
    return None


def _src_group(key, stem):
    """Subfolder of an image's src/ directory that a unit named `stem` goes in."""
    groups = _src_layout()["groups"].get("bns" if key.startswith("bns.") else key)
    if not groups:
        return None
    prefix = stem.split("_", 1)[0]
    if prefix == "func":
        return "unsorted"
    for folder, prefixes in groups.items():
        if folder != "default" and prefix in prefixes:
            return folder
    return groups.get("default", False)


_MD_LINK_RE = re.compile(r"(\]\()([^)\s#]+)((?:#[^)\s]*)?\))")


def cmd_src_layout(args):
    """Move every src/ file to where tools/images.json and tools/src_layout.json
    say it belongs (git mv), then rewrite every tracked text file that names a
    moved path: relative Markdown links are re-resolved from each file's own
    location, and repo-relative mentions (`src/main/Foo.c`, `src/minigames/ski_kidz_racing`) are
    replaced. Renames never change compiled bytes; build.sh all still checks."""
    tracked = subprocess.run(["git", "ls-files", "src"], cwd=ROOT, capture_output=True,
                             text=True, check=True).stdout.split()
    moves, unknown = {}, set()
    for rel in tracked:
        p = Path(rel)
        owner = _src_owner(str(p.parent))
        if owner is None:
            continue
        key, root = owner
        dest_root = image_by_key(key)["src"]
        if p.suffix in (".c", ".s"):
            group = _src_group(key, p.stem)
            if group is False:
                unknown.add(f"{key}: {p.stem.split('_', 1)[0]}")
                continue
            dest = f"{dest_root}/{group}/{p.name}" if group else f"{dest_root}/{p.name}"
        else:
            # READMEs and other notes keep their place relative to the image root
            dest = f"{dest_root}/{str(p.relative_to(root))}"
        if dest != rel:
            moves[rel] = dest
    if unknown:
        sys.exit("src-layout: prefixes with no folder in tools/src_layout.json:\n  "
                 + "\n  ".join(sorted(unknown)))
    dir_moves = {}
    for old, new in moves.items():
        o, n = Path(old), Path(new)
        ko, kn = _src_owner(str(o.parent)), image_by_key(_src_owner(str(o.parent))[0])["src"]
        if ko[1] != kn:
            dir_moves[ko[1]] = kn
    print(f"src-layout: {len(moves)} file(s) to move"
          + (f"; directories: " + ", ".join(f"{a} -> {b}" for a, b in sorted(dir_moves.items()))
             if dir_moves else ""))
    if args.dry_run or not moves:
        for old, new in sorted(moves.items())[:40]:
            print(f"  {old} -> {new}")
        return
    for old, new in moves.items():
        (ROOT / new).parent.mkdir(parents=True, exist_ok=True)
        subprocess.run(["git", "mv", old, new], cwd=ROOT, check=True)
    for old in {str(Path(o).parent) for o in moves}:
        d = ROOT / old
        while d != ROOT / "src" and d.exists() and not any(d.iterdir()):
            d.rmdir()
            d = d.parent

    # rewrite references in every tracked text file
    files = subprocess.run(["git", "ls-files"], cwd=ROOT, capture_output=True,
                           text=True, check=True).stdout.split("\n")
    back = {new: old for old, new in moves.items()}
    exact = sorted(moves, key=len, reverse=True)
    exact_re = re.compile(r"(?<![\w])(" + "|".join(map(re.escape, exact)) + r")(?![\w])")
    dirs_re = (re.compile(r"(?<![\w])(" + "|".join(map(re.escape, sorted(dir_moves, key=len, reverse=True)))
                          + r")(?![\w])") if dir_moves else None)
    changed = 0
    for rel in filter(None, files):
        path = ROOT / rel
        if path.suffix not in (".md", ".c", ".h", ".s", ".json", ".py", ".sh", ".txt", ".yaml",
                               ".yml", ".csv", ".tsv", ".lua") or not path.is_file():
            continue
        if rel.startswith("tools/asm_layout/"):
            continue
        try:
            text = path.read_text()
        except UnicodeDecodeError:
            continue
        orig = text
        if path.suffix == ".md":
            here_old = Path(back.get(rel, rel)).parent

            def relink(m, here_old=here_old, here_new=Path(rel).parent):
                target = m.group(2)
                if "://" in target or target.startswith(("mailto:", "/")):
                    return m.group(0)
                resolved = os.path.normpath(here_old / target)
                if not ((ROOT / resolved).exists() or resolved in moves
                        or any(resolved == od or resolved.startswith(od + "/") for od in dir_moves)):
                    return m.group(0)
                new_target = moves.get(resolved, resolved)
                for od, nd in dir_moves.items():
                    if new_target == od or new_target.startswith(od + "/"):
                        new_target = nd + new_target[len(od):]
                out = os.path.relpath(new_target, here_new)
                return m.group(1) + out + m.group(3)
            text = _MD_LINK_RE.sub(relink, text)
        text = exact_re.sub(lambda m: moves[m.group(1)], text)
        if dirs_re:
            text = dirs_re.sub(lambda m: dir_moves[m.group(1)], text)
        if text != orig:
            path.write_text(text)
            changed += 1
    print(f"src-layout: moved {len(moves)} file(s), rewrote paths in {changed} file(s)")


def _merge_match_branches(branches):
    """Cherry-pick each match commit onto main, clean up worktree + branch,
    then rebuild to verify the combined result is still byte-identical.

    The rebuild verifies the image each landed unit BELONGS to, worked out from
    its path, not whatever $APE_IMAGE happens to say. Running `ape.py
    mizuchi-merge` bare -- which is the documented recovery when a batch stalls,
    so it is used exactly when something has already gone wrong -- leaves
    IMAGE_KEY at main, and five BNS matches were then "verified" by rebuilding
    SCES_015.64, a binary they do not touch. Same vacuous proof as a unit landing
    outside the image's src/ directory, from the other end. Paths decide it and
    addresses cannot: two BNS segments genuinely share the 0x80136000 slot."""
    landed, touched = [], set()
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
            files = subprocess.run(["git", "show", "--name-only", "--pretty=format:",
                                    "HEAD"], cwd=ROOT, capture_output=True,
                                   text=True).stdout.split()
            for f in files:
                if not f.startswith("src/") or not f.endswith(".c"):
                    continue
                key = _image_of_src_path(f)
                if key is None:
                    sys.exit(f"mizuchi-merge: {b} landed {f}, which belongs to no "
                             f"image in tools/images.json — nothing would verify "
                             f"it, so the merge is refusing rather than passing it")
                touched.add(key)
        path = wt_of.get(f"refs/heads/{b}")
        if path:
            subprocess.run(["git", "worktree", "remove", "--force", path],
                           cwd=ROOT, capture_output=True)
        subprocess.run(["git", "branch", "-D", b], cwd=ROOT, capture_output=True)
    subprocess.run(["git", "worktree", "prune"], cwd=ROOT, capture_output=True)

    if landed:
        images_to_build = sorted(touched) or [IMAGE_KEY]
        print(f"mizuchi-merge: landed {len(landed)} match(es) on main; verifying "
              f"{', '.join(images_to_build)}")
        for key in images_to_build:
            subprocess.run(["bash", "build.sh"] + ([] if key == "main" else [key]),
                           cwd=ROOT, check=True)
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


def _preflight_image_tracked():
    """Abort now if the worktree builds could not reproduce this image's dump.

    The Mizuchi integrator verifies every match inside a git worktree branched
    from HEAD. The dumps themselves are gitignored (they are the game
    disassembled): the integrator copies asm/*.s in beside orig/, and the
    worktree's build.sh checks them against the COMMITTED layout with asm-sync.
    So the layout must be committed and unmodified, and this tree's dump must
    match it -- otherwise every verification fails and the batch reports 0
    matches while run-results-*.json all say "Perfect match".

    That cost a full 40-function run on bns.098000 (2026-08-28, back when the
    dumps themselves were committed): 35 real matches rejected, recovered
    afterwards straight out of the JSON."""
    lay = _layout_path(IMAGE_KEY)
    rel = lay.relative_to(ROOT)
    if not lay.exists():
        sys.exit(f"mizuchi-batch: {rel} does not exist -- disassemble the image "
                 f"(`ape.py disasm --image {IMAGE_KEY}`) and capture it with "
                 f"`ape.py asm-layout --image {IMAGE_KEY}`")
    cmd_asm_sync(argparse.Namespace())
    tracked = subprocess.run(["git", "ls-files", "--error-unmatch", str(rel)],
                             cwd=ROOT, capture_output=True).returncode == 0
    clean = subprocess.run(["git", "diff", "--quiet", "HEAD", "--", str(rel)],
                           cwd=ROOT).returncode == 0
    if not (tracked and clean):
        sys.exit(
            f"mizuchi-batch: {rel} is not committed as it stands.\n"
            f"  The integrator verifies matches in a worktree branched from "
            f"HEAD, so a layout that differs from HEAD makes EVERY match fail its "
            f"build\n  and the batch reports 0 matches for reasons that have "
            f"nothing to do with the model.\n"
            f"  Fix: git add {rel} && git commit")


def _preflight_claude(node, mizuchi, env):
    """Abort now if the cached Claude login is dead.

    The Agent SDK retries a 401 internally for ~190 s and then reports nothing
    useful, so Mizuchi logs it as `TTFT timeout: no API response within
    180000ms` — identical to a slow model. An expired token therefore looks
    like bad luck and burns a whole batch (functions x attempts x 180 s) without
    making a single real call. One cheap query up front tells them apart."""
    js = ("import {query} from '@anthropic-ai/claude-agent-sdk';"
          "const q = query({prompt: 'Reply with: ok', options: {maxTurns: 1}});"
          "for await (const m of q) if (m.type === 'result') {"
          "  console.log(m.is_error ? 'ERR ' + String(m.result).slice(0, 300) : 'OK');"
          "  process.exit(0); }"
          "console.log('ERR stream ended with no result');")
    try:
        # a healthy login answers in ~5 s; the wait is long enough for the SDK to
        # stop retrying and hand over the real error (a 401 takes it ~190 s)
        p = subprocess.run([node, "--input-type=module", "-e", js], cwd=mizuchi,
                           env=env, capture_output=True, text=True, timeout=240)
        out = (p.stdout or p.stderr).strip().splitlines()[-1:] or [""]
        out = out[0]
    except subprocess.TimeoutExpired:
        out = "ERR no response in 240s"
    if out.startswith("OK"):
        return
    sys.exit(f"mizuchi-batch: Claude is not answering - {out}\n"
             "  every attempt would time out. Log in again (`claude` in a "
             "terminal, then /login) and rerun.")


def _assert_matches_are_built(matched):
    """Refuse a match whose C unit the build does not even compile.

    The whole-image rebuild is the second, independent proof behind every
    match -- but it only proves anything if the new unit is IN it. A unit
    written outside the selected image's src/ directory is silently ignored by
    src_files(), so build.sh rebuilds the untouched image, reports
    byte-identical, and the match "verifies" without having been tested at all.
    Every attempt would pass that way. It happened on the first BNS round:
    Mizuchi derives its own destination from nonMatchingAsmFolders and wrote to
    src/bns.000000/ while the image reads src/bns/000000_cutscene/. The five landed
    bodies turned out to be correct, which is precisely why it would have gone
    unnoticed -- the picker draws easiest-first, so a run starts with the
    trivial functions an empty stub happens to match.

    Same failure as mizuchi.yaml's verifyBuildScript left pointing at the main
    EXE (see _image_subs), reached by a different route: the build is real, the
    match is not in it."""
    by_addr = src_by_addr()
    stray = [n for n in matched if addr_of(n) not in by_addr]
    if not stray:
        return
    img = image_by_key(IMAGE_KEY)
    found = {p.parent.relative_to(ROOT) for p in ROOT.glob("src/**/*.c")
             if addr_in_name(p.stem) in {addr_of(n) for n in stray}}
    sys.exit(
        f"mizuchi-batch: {len(stray)} match(es) landed outside {img['src']}/, "
        f"so the build never compiled them and the byte-identical verdict "
        f"proved nothing: {', '.join(sorted(stray))}\n"
        + (f"  found instead in: {', '.join(sorted(map(str, found)))}\n" if found else "")
        + f"  Mizuchi derives its destination from nonMatchingAsmFolders "
          f"(asm/funcs.{IMAGE_KEY} -> src/{IMAGE_KEY}); that has to agree with "
          f"this image's src directory in tools/images.json.")


def cmd_mizuchi_batch(args):
    env, mizuchi, node, cli = _mizuchi_env()
    cfg = _base_config()
    _preflight_image_tracked()
    _preflight_claude(node, mizuchi, env)
    tiers = _tier_specs(args.models)
    skip_file = SKIP_FILE
    skip_raw = _skip_raw()
    if skip_raw:
        # the file is untracked, so git cannot get it back if this goes wrong
        shutil.copyfile(skip_file, skip_file.with_suffix(".json.bak"))
        migrated = _migrate_skip(skip_raw)
        if migrated is not None:
            skip_raw = migrated
            skip_file.write_text(json.dumps({"failed": skip_raw}, indent=1))
    if args.retry_failed:
        # only THIS image's entries are reconsidered, and only they are dropped
        # from the file: the old behaviour started from an empty set and then
        # overwrote skip.json with just this run's failures, losing 40 accumulated
        # entries on 2026-08-06.
        skip_raw = [e for e in skip_raw if not e.startswith(IMAGE_KEY + ":")]
        print(f"mizuchi-batch: --retry-failed; {IMAGE_KEY}'s entries released, "
              f"previous skip-list saved to "
              f"{skip_file.with_suffix('.json.bak').relative_to(ROOT)}")
    skip = _skip_for_image(skip_raw, IMAGE_KEY)

    for rnd in range(1, args.rounds + 1):
        print(f"\n===== mizuchi-batch round {rnd}/{args.rounds} =====")

        # fresh baseline: byte-identical build + regenerated asm/funcs, objects, map.
        # The image key is explicit: without it build.sh defaults to main, so the
        # baseline rebuilt SCES_015.64 while the picker drew MINI3 functions, and
        # asm/funcs.<img> was never re-prepped -- leaving every function matched
        # this round still in the pool for the next one to draw again.
        subprocess.run(["bash", "build.sh", IMAGE_KEY], cwd=ROOT, check=True)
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

        # rich prompts via the Atlas API (reuse a server serving this project,
        # otherwise spawn our own; _atlas_endpoint loads the project as it probes)
        base, spawned = _atlas_endpoint(names[0], node, cli, mizuchi, env, cfg)
        try:
            prompts = ROOT / "prompts"
            shutil.rmtree(prompts, ignore_errors=True)
            prompts.mkdir()
            for n in names:
                prompt = _http_json("/api/buildPrompt", {"functionId": n}, base)["prompt"]
                asm = (funcs_asm_dir() / f"{n}.s").read_text()
                _http_json("/api/savePrompt",
                           {"functionName": n, "promptContent": prompt, "asm": asm}, base)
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
                dead, refused, limit_hit = _attempt_outcomes(set(survivors), res)
                # A function Mizuchi matches WITHOUT ever calling Claude reaches
                # _attempt_outcomes with no claude-runner result at all, which is
                # indistinguishable there from a process death. Trivial stubs do
                # exactly that: the first BNS round matched five `jr $ra` bodies
                # with no attempt, and the abort below then killed a healthy
                # 8-round batch on "every Claude call died" while holding a 5/5
                # result. A landed match branch proves the pick did not die.
                dead -= {n for n in survivors if _branch_ahead(f"mizuchi/{n}")}
                if refused:
                    print(f"round {rnd}: {len(refused)} function(s) refused by the API "
                          f"(deterministic, so skip-listed rather than re-drawn): "
                          f"{', '.join(sorted(refused))}")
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
        skip_raw = sorted(set(skip_raw) | {f"{IMAGE_KEY}:{n}" for n in failed})
        skip_file.parent.mkdir(exist_ok=True)
        skip_file.write_text(json.dumps({"failed": skip_raw}, indent=1))

        if matched and not args.no_merge:
            _merge_match_branches([f"mizuchi/{n}" for n in matched])
            # after the merge, never before: until then a match is still on its
            # mizuchi/* branch and the working tree legitimately does not have it
            _assert_matches_are_built(matched)
        _open_latest_report()
        print(f"round {rnd}: matched {len(matched)}/{len(names)}"
              + (f" ({', '.join(matched)})" if matched else "")
              + (f", failed: {', '.join(failed)}" if failed else ""))
        if abort:
            sys.exit(f"mizuchi-batch: {abort}")


def cmd_mizuchi_status(_args):
    _SRC_BY_ADDR = src_by_addr()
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
            if addr_in_name(n) in _SRC_BY_ADDR:
                state = "landed"
            elif _branch_ahead(f"mizuchi/{n}"):
                state = "matched"
            else:
                state = "open" if not (batch or pipeline) else "pending"
            states.append(f"{n} [{state}]")
        print(f"round: {len(prompts)} functions: " + ", ".join(states))

    map_json = BUILD / "gen" / "map.json"
    if map_json.exists():
        mapping = json.loads(map_json.read_text())
        matched = sum(1 for v in mapping.values() if v["source"].startswith("src"))
        libbed = handwritten = split = open_fns = 0
        for s in funcs_asm_dir().glob("*.s"):
            open_fns += 1
            text = s.read_text()
            if (addr_in_name(s.stem) or 0) in PSYQ_LIB_RANGE:
                libbed += 1
            elif "handwritten instruction" in text:
                handwritten += 1
            elif _needs_split_codegen(text):
                split += 1
        print(f"total: {matched} matched, {open_fns} open"
              f" ({libbed} Psy-Q lib, {handwritten} data/hand-asm,"
              f" {split} build on GCC 2.8.1)")

    raw = _skip_raw()
    if raw:
        mine = _skip_for_image(raw, IMAGE_KEY)
        print(f"skip-list: {len(raw)} entries disc-wide, {len(mine)} blocking "
              f"{IMAGE_KEY} (--retry-failed to reconsider)")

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


RE_JTBL_COSMETIC_CUR = re.compile(r"`[^`]*%(?:hi|lo)\(\[\.rodata\]\)[^`]*`")
RE_JTBL_COSMETIC_TGT = re.compile(r"`[^`]*%(?:hi|lo)\(jtbl_[0-9A-Fa-f]{8}\)[^`]*`")


def _jtbl_only_differences(diffs):
    """True when every difference objdiff reported is the jtbl symbol rendering.

    A compiled switch reaches its table through the local .rodata section symbol;
    the target dump names it, because spimdisasm gives every address a symbol. Same
    address once linked, different objects, so objdiff calls each site an
    ARGUMENT_MISMATCH. Nothing else differing means the .text is already identical
    and only build.sh can settle the .rodata -- which objdiff never compared."""
    cur = [l for l in diffs if l.startswith("- Current:")]
    tgt = [l for l in diffs if l.startswith("- Target:")]
    if not cur or len(cur) != len(tgt):
        return False
    kinds = {l.split("(", 1)[1].rstrip("):") for l in diffs if l.startswith("Difference ")}
    if kinds - {"ARGUMENT_MISMATCH"}:
        return False
    return (all(RE_JTBL_COSMETIC_CUR.search(l) for l in cur)
            and all(RE_JTBL_COSMETIC_TGT.search(l) for l in tgt))


def _latest_run_results():
    runs = sorted(ROOT.glob("mizuchi-out/jobs/*/run-results-*.json"),
                  key=lambda p: p.stat().st_mtime)
    if not runs:
        return []
    stamp = runs[-1].name
    return [p for p in ROOT.glob(f"mizuchi-out/jobs/*/{stamp}")]


def cmd_jtbl_recover(_args):
    """Land switch functions the last run solved and objdiff threw away.

    objdiff compares .text, a jump table lives in .rodata, so it can neither see
    a wrong table nor forgive the cosmetic symbol difference a right one still
    carries -- every jump-table function fails it no matter what the model wrote.
    func_800689CC and func_80054870 were both byte-identical when the 2026-09-08
    run recorded them as failures. build.sh is the only authority here."""
    # images.json already resolves this per image, including the per-segment
    # src/bns/<OFFSET> a carved BNS module uses -- hardcoding src/<key> instead
    # crashed on the first bns candidate with a missing directory.
    src = ROOT / image_by_key(IMAGE_KEY)["src"]
    src.mkdir(parents=True, exist_ok=True)
    cands = {}
    for rf in _latest_run_results():
        for r in json.loads(rf.read_text()).get("results", []):
            if r.get("success"):
                continue
            for at in r.get("attempts") or []:
                plugins = {x["pluginId"]: x for x in at.get("pluginResults", [])}
                od = plugins.get("objdiff") or {}
                if od.get("status") != "failure":
                    continue
                if not _jtbl_only_differences((od.get("data") or {}).get("differences") or []):
                    continue
                code = (plugins.get("claude-runner", {}).get("data") or {}).get("generatedCode")
                if code:
                    cands[r["functionName"]] = code
    if not cands:
        print("jtbl-recover: no jtbl-only objdiff failures in the last run")
        return
    print(f"jtbl-recover: {len(cands)} candidate(s): {', '.join(sorted(cands))}")

    written = []
    for name, code in cands.items():
        f = src / f"{name}.c"
        if f.exists():
            continue  # already matched; never clobber a landed source
        if not code.lstrip().startswith('#include "ctx.h"'):
            code = '#include "ctx.h"\n\n' + code
        f.write_text(code)
        written.append(name)

    # Drop offenders and rebuild until the image hashes clean. A wrong table can
    # abort the LINK (its ASSERT fires before any hash), so a failing candidate
    # has to be removed by name rather than diagnosed from the final report.
    while written:
        out = subprocess.run(["bash", "build.sh", IMAGE_KEY], cwd=ROOT,
                             capture_output=True, text=True)
        log = out.stdout + out.stderr
        if "is byte-identical" in log:
            break
        bad = {m for m in written
               if re.search(rf"SIZE MISMATCH in jtbl of {m}\b", log)
               or re.search(rf"FAIL .*\b{m}\.c\b", log)}
        if not bad:
            bad = set(written)  # cannot attribute it: back them all out
        for m in sorted(bad):
            (src / f"{m}.c").unlink(missing_ok=True)
            written.remove(m)
        print(f"jtbl-recover: backing out {', '.join(sorted(bad))}")

    for name in cands:
        if name not in written:
            _skip_add(f"{IMAGE_KEY}:{name}")
    if written:
        print(f"jtbl-recover: LANDED {len(written)}: {', '.join(sorted(written))} "
              f"-- staged in {src.relative_to(ROOT)}, commit them")
    else:
        print("jtbl-recover: nothing verified byte-identical")


def _skip_add(entry):
    raw = _skip_raw()
    if entry not in raw:
        SKIP_FILE.parent.mkdir(parents=True, exist_ok=True)
        SKIP_FILE.write_text(json.dumps({"failed": raw + [entry]}, indent=1))


def cmd_mizuchi_merge(_args):
    branches = subprocess.run(["git", "branch", "--list", "mizuchi/*", "--format=%(refname:short)"],
                              cwd=ROOT, capture_output=True, text=True).stdout.split()
    if not branches:
        print("mizuchi-merge: no mizuchi/* branches")
        return
    landed = _merge_match_branches(branches)
    print(f"mizuchi-merge: {len(landed)} landed, {len(branches) - len(landed)} cleaned up")


# ==============================================================================
# progress: regenerate the disc chart, per-image bars + the function grid
# ==============================================================================
# One cell per 800.s function in address order: green = matched (C in src/),
# gray outline = open, builds with GCC 2.7.2, purple outline = open, builds
# with GCC 2.8.1, blue = Psy-Q library code (to be signature-named), amber =
# handwritten assembly (tools/handwritten_asm.json: crt0 entries and COP0
# code no compiler emits), which stays asm and counts as done in its own class.
# progress.svg is the DISC chart (a bar per image, weighted by function count);
# the main EXE's own four-way bar is .github/progress/bar-main.svg, sitting with
# the grid it describes. Keeping them apart is the point: the README's headline
# number has to be the disc's, not the one image that happens to be furthest
# along. The grid itself is inline HTML in README.md between the markers, one <img> per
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
#
# The section is per IMAGE, not just per function: the disc carries the boot EXE
# plus four overlays (tools/images.json), and the overlays hold twice the code
# the main EXE does, so a bare main-EXE percentage reads far more finished than
# the disc is. Each image gets its own section with its disc facts and status;
# only images with `grid: true` (i.e. a disassembly to enumerate) get
# a function grid, the rest state what blocks them.

GRID_BEGIN = "<!-- progress-grid:begin -- generated by `ape.py progress`, do not edit -->"
GRID_END = "<!-- progress-grid:end -->"
GRID_DIR = "docs/progress"        # the per-function grids (too big for the README)
CELL_DIR = ".github/progress"          # 14x14 cell sprites the grid <img>s point at
CELL_FILE = {"m": "m", "o": "o", "s": "s", "p": "p", "P": "sdk", "h": "hand"}  # macOS is
# case-insensitive: P.svg would silently overwrite p.svg
CELL_RECTS = {
    "m": '<rect x="1" y="1" width="12" height="12" rx="2" fill="#3fb950"/>',
    "o": '<rect x="1.5" y="1.5" width="11" height="11" rx="2" fill="none" stroke="#80808066"/>',
    "s": '<rect x="1.5" y="1.5" width="11" height="11" rx="2" fill="none" stroke="#a371f7aa"/>',
    "p": '<rect x="1" y="1" width="12" height="12" rx="2" fill="#58a6ff59"/>',
    "P": '<rect x="1" y="1" width="12" height="12" rx="2" fill="#58a6ff"/>',
    "h": '<rect x="1" y="1" width="12" height="12" rx="2" fill="#d29922"/>',
}
STATUS_LABEL = {"m": "matched", "o": "open (GCC 2.7.2)",
                "s": "open (GCC 2.8.1)", "p": "Psy-Q library",
                "P": "linked from Psy-Q SDK 4.5 objects",
                "h": "handwritten assembly, stays asm"}
IMAGES_JSON = ROOT / "tools" / "images.json"
HANDWRITTEN_JSON = ROOT / "tools" / "handwritten_asm.json"


def _pct(n, d):
    """n/d as a one-decimal percentage, rounded DOWN: 2,128 of 2,129 must not
    read "100.0%" while a function is still open."""
    return f"{math.floor(n * 1000 / d) / 10:.1f}%" if d else "—"


def _handwritten(key):
    """VRAM addresses of one image key's handwritten-assembly functions."""
    if not HANDWRITTEN_JSON.exists():
        return set()
    return {int(a, 16) for a in json.loads(HANDWRITTEN_JSON.read_text()).get(key, {})}


def images():
    """Every code image on the disc, from tools/images.json, in disc order."""
    return json.loads(IMAGES_JSON.read_text())["images"]


def _psyq_json(key, which):
    """One image's psyq-match results as {VRAM address -> record}.

    The four PS-EXE images key these files by VRAM directly. The BNS files are
    the exception: there is ONE pair for the whole container, keyed by container
    offset, because the 43 modules share address slots -- so a segment's rows
    are the ones tagged with its own `segment`, re-keyed on their `vaddr`."""
    names, link = psyq_paths("bns" if key.startswith("bns.") else key)
    path = names if which == "names" else link
    if not path.exists():
        return {}
    raw = {a: v for a, v in json.loads(path.read_text()).items()
           if a.startswith("0x")}          # the files also carry __gp0__ etc.
    if not key.startswith("bns."):
        return raw
    seg = "0x" + key.split(".", 1)[1]
    return {v["vaddr"]: v for v in raw.values() if v.get("segment") == seg}


def _sdk_extents(key):
    """VRAM extents linked from Psy-Q SDK objects, read from the committed
    psyq_link files rather than build/gen/map.json. The build map only ever
    describes the image built last, which is the single reason the function
    grid used to exist for the main EXE alone."""
    return sorted((int(a, 16), int(a, 16) + v["size"])
                  for a, v in _psyq_json(key, "link").items())


def _segment_keys(img):
    """The concrete image keys behind one images.json row. KKIIDDZZ.BNS is a
    container: its carved modules are separate images with their own asm dumps,
    and the row covers all of them end to end."""
    if img["key"] != "bns":
        return [img["key"]]
    return [k for k in dump_keys() if k.startswith("bns.")]


def _cells_for_row(img):
    """(cells, counts) for one images.json row -- one cell per function in the
    image's own disassembly, in address order.

    Classes: m = decompiled by us (C in src/), P = linked from Psy-Q SDK 4.5
    objects, p = Psy-Q library code not yet linked, h = handwritten assembly
    (tools/handwritten_asm.json), s/o = open game code, split by which
    compiler its codegen needs. Every image is enumerated from its own
    asm dump, so the function totals here are exact -- images.json's `funcs` is
    a `jr $ra` count that overestimates by ~9%."""
    cells, counts = [], {"m": 0, "o": 0, "s": 0, "p": 0, "P": 0, "h": 0}
    for key in _segment_keys(img):
        try:
            select_image(key)
        except SystemExit:
            continue                       # not carved/disassembled yet
        lines, funcs, _ = parse_800()
        by_addr, ext, hand = src_by_addr(), _sdk_extents(key), _handwritten(key)
        for n, f in sorted(funcs.items(), key=lambda kv: kv[1]["start_off"]):
            vram, addr = vram_of(f["start_off"]), addr_in_name(n)
            if addr in by_addr:
                c = "m"
            elif any(lo <= vram < hi for lo, hi in ext):
                c = "P"
            elif vram in hand:
                c = "h"
                hs = sorted((ROOT / image_by_key(key)["src"]).rglob(f"*{vram:08X}.s"))
                if hs:
                    by_addr[addr] = hs[0]
            elif key == "main" and vram in PSYQ_LIB_RANGE:
                c = "p"
            elif _needs_split_codegen(func_asm_text(lines, f)):
                c = "s"
            else:
                c = "o"
            counts[c] += 1
            cells.append((n, c, by_addr.get(addr), key))
    return cells, counts


def _stat(img, counts):
    """One row of the progress table.

    `done` counts Psy-Q SDK functions alongside the decompiled ones, because
    they ARE done -- linked from the shipped 4.5 objects on a byte-exact relink
    proof. They are simply done by linking rather than by decompiling, so they
    stay a segment of their own everywhere they appear, never merged into the
    green. Handwritten assembly (`hand`) is done the same way: it stays asm by
    nature, so it is its own segment too. `game` is the code this project
    writes in C -- everything else."""
    total = sum(counts.values())
    sdk = counts["P"] + counts["p"]
    hand = counts["h"]
    return {"img": img, "counts": counts, "total": total, "sdk": sdk,
            "hand": hand, "matched": counts["m"], "game": total - sdk - hand,
            "done": counts["m"] + sdk + hand}


# ------------------------------------------------------------------ svg pieces
# Both charts are plain <img>-embedded SVG, so they get no CSS from the page and
# no hover: every colour has to read on GitHub's light AND dark background. That
# rules out near-black/near-white text (#8b949e is the mid grey that works on
# both) and means the "remaining" track is an alpha grey over whatever is behind
# it rather than a flat fill.
BAR_W = 770                       # == the function grid's width (55 cells x 14px)
C_MATCH, C_SDK, C_HAND, C_TRACK = "#3fb950", "#58a6ff", "#d29922", "#80808026"
SVG_STYLE = [
    ".f rect{width:10px;height:10px;rx:2}",
    ".m{fill:#3fb950}",
    ".o{fill:none;stroke:#80808066}",
    ".s{fill:none;stroke:#a371f7aa}",
    ".p{fill:#58a6ff59}",
    ".P{fill:#58a6ff}",
    ".h{fill:#d29922}",
    ".r{fill:#8080804d}",
    "text{font:600 13px -apple-system,BlinkMacSystemFont,'Segoe UI',Helvetica,Arial,sans-serif;fill:#8b949e}",
    ".sub{font-weight:400;font-size:12px}",
    ".mono{font:600 11px ui-monospace,SFMono-Regular,Menlo,Consolas,monospace}",
]


def _svg_open(width, height, label):
    return [f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
            f'viewBox="0 0 {width} {height}" role="img" aria-label="{label}">',
            "<style>", *SVG_STYLE, "</style>"]


def _bar(uid, x, y, width, height, segs):
    """A rounded track with `segs` -- (count, total, colour) -- laid end to end.

    The fills are square rects behind a rounded clipPath rather than rounded
    themselves, so a segment that ends mid-bar butts flush against the next one
    instead of showing a pill seam."""
    r = height / 2
    box = f'x="{x:.1f}" y="{y}" width="{width:.1f}" height="{height}"'
    out = [f'<clipPath id="{uid}"><rect {box} rx="{r}"/></clipPath>',
           f'<g clip-path="url(#{uid})"><rect {box} fill="{C_TRACK}"/>']
    cx = float(x)
    for count, total, colour in segs:
        w = width * count / total if total else 0
        if colour and w > 0:
            out.append(f'<rect x="{cx:.1f}" y="{y}" width="{w:.1f}" '
                       f'height="{height}" fill="{colour}"/>')
        cx += w
    out.append("</g>")
    return out


def _legend(items, y):
    """Swatch + label pairs laid left to right. Advance is measured off the
    label length because an <img> SVG cannot ask the renderer for text metrics;
    6.3px/char is the 12px system-font average and leaves slack at 22px."""
    out, x = [], 0
    for cls, label in items:
        out.append(f'<g class="f {cls}"><rect x="{x}" y="{y}"/></g>')
        out.append(f'<text x="{x + 15}" y="{y + 9}" class="sub">{label}</text>')
        x += 15 + int(len(label) * 6.3) + 22
    return out


def _disc_svg(stats):
    """The whole disc in one chart: game code decompiled, then a row per image.

    Each row's track is proportional to that image's share of the disc's game
    code, so the overlays read at their real weight -- KKIIDDZZ.BNS is a wider
    bar than the main EXE. Percentages alone would show five equal bars and hide
    that most of the disc's code is not in the executable at all."""
    track_x, track_max, row_h = 112, 480, 20
    rows_y, leg_gap = 44, 10
    height = rows_y + row_h * len(stats) + leg_gap + 14

    matched = sum(s["matched"] for s in stats)
    sdk = sum(s["sdk"] for s in stats)
    hand = sum(s["hand"] for s in stats)
    total = sum(s["total"] for s in stats)
    done = matched + sdk + hand

    svg = _svg_open(BAR_W, height, "decompilation progress, whole disc")
    svg += [f'<text x="0" y="15">whole disc · {done:,} / {total:,} · '
            f'{_pct(done, total)}</text>',
            f'<text x="{BAR_W}" y="15" text-anchor="end" class="sub">'
            f'{matched:,} decompiled · {sdk:,} Psy-Q linked · {hand:,} handwritten asm</text>']
    svg += _bar("d", 0, 24, BAR_W, 8,
                [(matched, total, C_MATCH), (sdk, total, C_SDK), (hand, total, C_HAND)])

    widest = max(s["total"] for s in stats)
    for i, s in enumerate(stats):
        y = rows_y + i * row_h
        w = track_max * s["total"] / widest
        svg.append(f'<text x="0" y="{y + 14}" class="mono">{s["img"]["file"]}</text>')
        svg += _bar(f"b{i}", track_x, y + 5, w, 10,
                    [(s["matched"], s["total"], C_MATCH),
                     (s["sdk"], s["total"], C_SDK),
                     (s["hand"], s["total"], C_HAND)])
        pct = f'{_pct(s["done"], s["total"])}' if s["done"] else "—"
        svg.append(f'<text x="{BAR_W}" y="{y + 14}" text-anchor="end">{pct}</text>')
        svg.append(f'<text x="{BAR_W - 58}" y="{y + 14}" text-anchor="end" class="sub">'
                   f'{s["done"]:,} / {s["total"]:,}</text>')

    svg += _legend([("m", "decompiled"), ("P", "Psy-Q SDK linked"), ("h", "handwritten asm"),
                    ("r", "remaining")],
                   rows_y + row_h * len(stats) + leg_gap)
    svg.append("</svg>")
    return "\n".join(svg) + "\n"


def _image_bar_svg(key, counts, psyq_named):
    """One image's own bar, sized to sit directly above its function grid."""
    total = sum(counts.values())
    sdk = counts["P"] + counts["p"]
    game, done = total - sdk - counts["h"], counts["m"] + sdk + counts["h"]
    bar_y, leg_y = 24, 42

    svg = _svg_open(BAR_W, leg_y + 14, f"decompilation progress, {key}")
    svg += [f'<text x="0" y="15">{done:,} / {total:,} · {_pct(done, total)}</text>',
            f'<text x="{BAR_W}" y="15" text-anchor="end" class="sub">'
            f'{_pct(counts["m"], game)} of the game code written</text>'
            if game else '']
    svg += _bar(f"r{key}", 0, bar_y, BAR_W, 8,
                [(counts["m"], total, C_MATCH), (sdk, total, C_SDK),
                 (counts["h"], total, C_HAND), (counts["o"], total, None), (counts["s"], total, "#80808045")])

    items = [(c, label) for c, label in
             (("m", f"decompiled {counts['m']:,}"),
              ("P", f"Psy-Q SDK linked {counts['P']:,}"),
              ("p", f"Psy-Q asm {counts['p']:,}"),
              ("h", f"handwritten asm {counts['h']:,}"),
              ("o", f"open 2.7.2 {counts['o']:,}"),
              ("s", f"open 2.8.1 {counts['s']:,}")) if counts[c]]
    svg += _legend(items, leg_y)
    svg.append("</svg>")
    return "\n".join(svg) + "\n"


def _grid_html(cells, psyq_names, rel="../../"):
    """One <img> per function, in address order, wrapped in <sub>.

    GitHub's renderer gives every cell a hover tooltip (name, status) and links
    matched cells to their src/ file. Every href/src carries `rel` because the
    pages live at docs/progress/<image>.md, two levels below the paths these
    point at. <sub> is what keeps it dense: GitHub's
    stylesheet gives sub line-height:0, so the row pitch is the 14px cell height
    rather than the README's 24px text line-height. The sanitizer keeps exactly
    this markup (a/img/sub/br, title attrs, relative hrefs)."""
    cols = 55
    rows = []
    for i in range(0, len(cells), cols):
        row = []
        for n, c, src, key in cells[i:i + cols]:
            tip = f"{n} · {STATUS_LABEL[c]}"
            addr = addr_in_name(n)
            if c in "pP" and addr is not None:
                sdk = psyq_names.get(key, {}).get(f"0x{addr:08X}")
                if sdk:
                    tip = f"{n} = {sdk['name']} · {STATUS_LABEL[c]}"
            if c in "mh" and src is not None:
                # the src file may carry a renamed symbol; link to the real file
                # and show that name, or the link 404s after any rename
                if src.stem != n:
                    tip = f"{src.stem} ({n}) · {STATUS_LABEL[c]}"
                row.append(f'<a href="{rel}{src.relative_to(ROOT).as_posix()}" '
                           f'title="{tip}"><img src="{rel}{CELL_DIR}/{CELL_FILE[c]}.svg"></a>')
            else:
                row.append(f'<img src="{rel}{CELL_DIR}/{CELL_FILE[c]}.svg" title="{tip}">')
        rows.append("".join(row))
    return "<sub>" + "<br>\n".join(rows) + "</sub>"


def _image_sections(stats, grids):
    """Disc chart + overview table. Each image's row links to its grid page
    (docs/progress/<image>.md), which carries the per-image detail."""
    rows = []
    disc_size = sum(s["img"]["size"] for s in stats)
    disc_total = sum(s["total"] for s in stats)
    disc_matched = sum(s["matched"] for s in stats)
    disc_sdk = sum(s["sdk"] for s in stats)
    disc_hand = sum(s["hand"] for s in stats)

    for s in stats:
        img = s["img"]
        pct = f"**{_pct(s['done'], s['total'])}**" if s["done"] else "—"
        name = (f"[`{img['file']}`]({GRID_DIR}/{s['key']}.md)" if s["key"] in grids
                else f"`{img['file']}`")
        rows.append(f"| {name} | {img.get('short', img['title'])} | {s['total']:,} | {s['matched']:,} "
                    f"| {s['sdk']:,} | {s['hand']:,} | {pct} |")

    rows.append(f"| **whole disc** | | **{disc_total:,}** "
                f"| **{disc_matched:,}** | **{disc_sdk:,}** | **{disc_hand:,}** "
                f"| **{_pct((disc_matched + disc_sdk + disc_hand), disc_total)}** |")
    table = ["| file | what it is | functions | decompiled | Psy-Q SDK | handwritten asm | done |",
             "|---|---|---|---|---|---|---|"] + rows
    return ("![Decompilation progress](progress.svg)\n\n"
            + "\n".join(table) + "\n\n"
            + "Click a file for a map of every function in it.\n")


def _grid_page(s, grids):
    """One image's grid page: every function in it, one cell each.

    A page per image rather than one for the disc, because GitHub stops
    rendering a markdown file past 512 KB and all five grids together are
    ~560 KB of <img> markup -- a single page would silently truncate mid-grid.
    They stay out of the README for the same reason."""
    img = s["img"]
    facts = [f"{img['size']:,} bytes", f"{s['total']:,} functions"]
    if img["load"]:
        facts.append(f"loads at {img['load']}")
    return "\n".join([
        f"# {img['file']} — every function", "",
        f"**{img['title']}.** {img['blurb']}", "",
        "<sub>" + " · ".join(facts) + "</sub>", "",
        f"{s['done']:,} of {s['total']:,} functions accounted for — "
        f"{s['matched']:,} decompiled"
        + (f", {s['sdk']:,} linked from the Psy-Q SDK" if s["sdk"] else "")
        + (f", {s['hand']:,} handwritten assembly." if s["hand"] else "."), "",
        "One cell per function, in address order. Hover for the name; a green cell "
        "links to its C source. Generated by `ape.py progress` — do not edit.", "",
        f"![{img['file']} progress](../../{CELL_DIR}/{grids[s['key']][0]})", "",
        grids[s["key"]][1], "",
        "[← back to the README](../../README.md)", ""])


def cmd_progress(args):
    """Regenerate progress.svg, the per-image bars and the README block.

    Every image is read from its OWN disassembly (asm-sync generates all of
    them) and its committed psyq_link file, not the build map, so
    one run draws all five whether or not they were just built -- and the run
    is identical whatever $APE_IMAGE says. The selected image is restored on
    the way out because select_image() mutates module globals."""
    saved = IMAGE_KEY
    cell_dir = ROOT / CELL_DIR
    cell_dir.mkdir(parents=True, exist_ok=True)
    for c, rect in CELL_RECTS.items():
        (cell_dir / f"{CELL_FILE[c]}.svg").write_text(
            f'<svg xmlns="http://www.w3.org/2000/svg" width="14" height="14">{rect}</svg>\n')

    psyq_names = {}
    stats, grids = [], {}
    for img in images():
        cells, counts = _cells_for_row(img)
        if not cells:
            continue
        s = _stat(img, counts)
        s["key"] = img["key"]
        stats.append(s)
        for key in _segment_keys(img):
            psyq_names[key] = _psyq_json(key, "names")
        bar = f"bar-{img['key']}.svg"
        (cell_dir / bar).write_text(_image_bar_svg(img["key"], counts, psyq_names))
        grids[img["key"]] = (bar, _grid_html(cells, psyq_names))

    Path(args.out).write_text(_disc_svg(stats))
    grid_dir = ROOT / GRID_DIR
    grid_dir.mkdir(parents=True, exist_ok=True)
    for s in stats:
        (grid_dir / f"{s['key']}.md").write_text(_grid_page(s, grids))

    block = GRID_BEGIN + "\n" + _image_sections(stats, grids) + GRID_END
    readme_path = ROOT / "README.md"
    readme = readme_path.read_text()
    if GRID_BEGIN in readme:
        head, rest = readme.split(GRID_BEGIN, 1)
        readme = head + block + rest.split(GRID_END, 1)[1]
    else:
        readme = readme.replace("![Decompilation progress](progress.svg)", block, 1)
    readme_path.write_text(readme)
    select_image(saved)

    matched = sum(s["matched"] for s in stats)
    sdk = sum(s["sdk"] for s in stats)
    hand = sum(s["hand"] for s in stats)
    total = sum(s["total"] for s in stats)
    game = sum(s["game"] for s in stats)
    done = matched + sdk + hand
    print(f"progress: {done:,} / {total:,} ({_pct(done, total)}) "
          f"across {len(stats)} images — {matched:,} decompiled, {sdk:,} Psy-Q "
          f"linked, {hand:,} handwritten asm, {game - matched:,} left -> {args.out} + README")


# ==============================================================================
# verified: how many NAMES are proven, not just how many functions match
# ==============================================================================
# A match proves the bytes; it says nothing about whether `Monkey_DecideAlert`
# really decides an alert. This section counts every name in the repo by the
# strongest evidence behind it:
#   game    proven in the running game (PCSX-Redux experiment, evidence record)
#   source  taken from an outside authority: Sony's SDK symbols and headers,
#           hardware register docs, the developers' own strings/labels, a file format
#   codeproof  (mechanical names only: maths, copies, lists, buffers, drivers) every word of the
#           name is decided by the byte-matched code itself, checked by a code audit; a name that
#           claims anything about the game world can never be codeproof
#   seen    (functions only) executed in a recorded game scene, behaviour not yet checked
#   code    inferred from reading the code only -- unverified
#   unnamed func_ADDR / D_ADDR / unkXX
# The ledger is experiments/runtime/verified.tsv (kind, image, key, level,
# evidence, note). Keys survive renames: a function or global is keyed by
# address, a struct field by Struct+0xOFFSET (or Struct.name when the header
# gives no offset). Coverage comes from experiments/runtime/coverage/*.tsv.
# Each row also names the exact name it vouches for, and `verified` exits 1 when
# the source no longer carries it (_verified_guard): evidence-backed names --
# developer strings, SDK, runtime results -- cannot be overridden silently.

VERIFIED_TSV = ROOT / "experiments/runtime/verified.tsv"
FIELD_USES_TSV = ROOT / "experiments/runtime/field-uses.tsv"
COVERAGE_DIR = ROOT / "experiments/runtime/coverage"
VERIFY_BEGIN = "<!-- verified:begin -- generated by `ape.py verified`, do not edit -->"
VERIFY_END = "<!-- verified:end -->"
V_LEVELS = ("game", "source", "codeproof", "seen", "code", "unnamed")
V_PROVEN = ("game", "source", "codeproof")
V_COLOUR = {"game": "#3fb950", "source": "#58a6ff", "codeproof": "#a371f7", "seen": "#3fb95059",
            "code": "#80808059", "unnamed": None}
V_LABEL = {"game": "proven in game", "source": "outside source", "codeproof": "proven by code",
           "seen": "seen running", "code": "code reading only", "unnamed": "unnamed"}


def _verified_ledger():
    """{(kind, image, key): (level, protected name, evidence)} from experiments/runtime/verified.tsv."""
    led = {}
    if VERIFIED_TSV.exists():
        for line in VERIFIED_TSV.read_text().splitlines():
            if not line.strip() or line.startswith("#"):
                continue
            c = line.split("\t")
            kind, image, key, level = c[:4]
            if level in V_PROVEN:
                k = (kind, image, key.upper() if kind != "field" else key)
                if k not in led or led[k][0] != "game":
                    led[k] = (level, c[5] if len(c) > 5 else "", c[4] if len(c) > 4 else "")
    return led


def _header_fields():
    """(struct, key, name) for every top-level field of every typedef struct in include/*.h.
    A member of a nested union/struct is not counted on its own; the union is, by the name after its `}`."""
    out = []
    member = re.compile(r"\s*[\w ]+?[\s*]+(\w+)\s*(\[[^\]]*\])?\s*(:\s*\d+)?;\s*(//\s*(0x[0-9A-Fa-f]+))?")
    closing = re.compile(r"\s*\}\s*(\w+)\s*(\[[^\]]*\])?;\s*(//\s*(0x[0-9A-Fa-f]+))?")
    for h in sorted((ROOT / "include").glob("*.h")):
        text = h.read_text()
        for m in re.finditer(r"typedef struct \w*\s*\{(.*?)\n\}\s*(\w+);", text, re.S):
            depth = 0
            for line in m.group(1).split("\n"):
                code = line.split("//")[0]
                f = None
                if depth == 0:
                    f = member.match(line)
                    if f and f.group(1) in ("struct", "union"):
                        f = None
                    if f:
                        name, off = f.group(1), f.group(5)
                elif depth == 1 and code.count("}") and not code.count("{"):
                    f = closing.match(line)
                    if f:
                        name, off = f.group(1), f.group(4)
                depth += code.count("{") - code.count("}")
                if f:
                    key = f"{m.group(2)}+0x{int(off, 16):X}" if off else f"{m.group(2)}.{name}"
                    out.append((m.group(2), key, name))
    return out


def _field_uses():
    """{(struct, field)} that some C code reads or writes by name (`ape.py field-uses`); None if never generated."""
    if not FIELD_USES_TSV.exists():
        return None
    return {tuple(l.split("\t")[:2]) for l in FIELD_USES_TSV.read_text().splitlines()
            if l and not l.startswith("#")}


def _field_uses_one(f):
    r = subprocess.run(["clang", "-target", "mipsel-unknown-none-elf", "-fsyntax-only", "-w", "-ferror-limit=0",
                        "-I", str(ROOT / "include"), "-I", str(f.parent), "-Xclang", "-ast-dump=json", str(f)],
                       capture_output=True, text=True)
    try:
        ast = json.loads(r.stdout)
    except ValueError:
        return f, None
    uses, stack = set(), [ast]
    while stack:
        n = stack.pop()
        if isinstance(n, dict):
            if n.get("kind") == "MemberExpr" and n.get("inner"):
                bt = n["inner"][0].get("type", {})
                for q in (bt.get("qualType", ""), bt.get("desugaredQualType", "")):
                    s = re.sub(r"\b(struct|union|const|volatile)\b", "", q.split("*")[0].split("[")[0]).strip()
                    s = s.replace(str(ROOT) + "/", "")   # clang names an anonymous struct by its file path: keep it repo-relative
                    if s:
                        uses.add((s, n.get("name", "")))
            stack.extend(n.values())
        elif isinstance(n, list):
            stack.extend(n)
    return f, uses


def cmd_field_uses(args):
    """Write experiments/runtime/field-uses.tsv: every (struct, field) that some C file reads or writes by
    name, from clang's AST of every src/**/*.c (so same-named fields of different structs are kept apart).
    `verified` counts an unnamed field that no code touches as "never used by the code"."""
    import concurrent.futures
    files = sorted((ROOT / "src").rglob("*.c"))
    uses, failed = set(), []
    with concurrent.futures.ProcessPoolExecutor() as ex:
        for f, u in ex.map(_field_uses_one, files, chunksize=16):
            if u is None:
                failed.append(f)
            else:
                uses |= u
    if failed:
        print(f"field-uses: clang could not parse {len(failed)} files; nothing written:", file=sys.stderr)
        for f in failed[:20]:
            print("  " + str(f.relative_to(ROOT)), file=sys.stderr)
        sys.exit(1)
    FIELD_USES_TSV.write_text("# struct\tfield -- read or written by name in some src/**/*.c "
                              "(generated by `ape.py field-uses`)\n"
                              + "".join(f"{s}\t{n}\n" for s, n in sorted(uses)))
    print(f"field-uses: {len(uses):,} struct fields used, from {len(files):,} files")


def _coverage_seen():
    seen = set()
    if COVERAGE_DIR.exists():
        for t in COVERAGE_DIR.glob("*.tsv"):
            for line in t.read_text().splitlines():
                c = line.split("\t")
                if len(c) >= 2 and c[1].startswith("0x"):
                    seen.add((c[0], f"{int(c[1], 16):08X}"))
    return seen


def _global_symbols():
    """{(image, ADDR): {names}} for every D_ADDR global the source mentions. An address in the overlay range
    belongs to the image whose files use it: BNS modules (and the minigames) reuse load addresses, so the
    same address is a different global in each of them."""
    def img_of(rel):
        if rel.startswith("src/main/") or rel.startswith("include/"):
            return "main"
        m = re.match(r"src/bns/([0-9A-F]{6})(?:_|/)", rel)
        if m:
            return "bns." + m.group(1)
        for k, d in (("mini1", "ski_kidz_racing"), ("mini2", "specter_boxing"), ("mini3", "banana")):
            if f"/minigames/{d}/" in rel:
                return k
        return "main"
    out, headers = {}, {}
    for p in list((ROOT / "src").rglob("*.c")) + list((ROOT / "include").glob("*.h")):
        rel = p.relative_to(ROOT).as_posix()
        img = img_of(rel)
        for a, n in re.findall(r"\bD_([0-9A-F]{8})(?:_(\w+))?", p.read_text(errors="replace")):
            if rel.startswith("include/") and int(a, 16) >= 0x80100000:
                headers.setdefault(a, set()).update([n] if n else [])   # an overlay global declared in a shared header
                continue
            key = ("main" if int(a, 16) < 0x80100000 else img, a)
            out.setdefault(key, set())
            if n:
                out[key].add(n)
    for a, names in headers.items():   # belongs to the images whose files use it, not to main
        users = [k for k in out if k[1] == a] or [("main", a)]
        for k in users:
            out.setdefault(k, set()).update(names)
    return out


def _verified_counts():
    led, seen = _verified_ledger(), _coverage_seen()
    funcs = dict.fromkeys(V_LEVELS, 0)
    saved = IMAGE_KEY
    for img in images():
        cells, _ = _cells_for_row(img)
        for n, c, src, key in cells:
            addr = addr_in_name(n)
            a = f"{addr:08X}" if addr is not None else ""
            name = src.stem if src is not None else n
            if c in "pP":
                lvl = "source"
            elif ("func", key, a) in led:
                lvl = led[("func", key, a)][0]
            elif name.startswith("func_"):
                lvl = "unnamed"
            elif addr is not None and _psyq_json(key, "names").get(f"0x{addr:08X}", {}).get("name") == \
                    re.sub(r"_[0-9A-F]{8}$", "", name):
                lvl = "source"
            elif (key, a) in seen:
                lvl = "seen"
            else:
                lvl = "code"
            funcs[lvl] += 1
    select_image(saved)

    fields = dict.fromkeys(V_LEVELS, 0)
    fields["unused"] = 0
    used = _field_uses()
    for struct, key, name in _header_fields():
        if re.match(r"(unk|pad|_)", name) and ("field", "-", key) not in led:
            lvl = "unused" if used is not None and (struct, name) not in used else "unnamed"
        elif ("field", "-", key) in led:
            lvl = led[("field", "-", key)][0]
        else:
            lvl = "code"
        fields[lvl] += 1

    globs = dict.fromkeys(V_LEVELS, 0)
    for (img, a), names in _global_symbols().items():
        if ("global", img, a) in led:
            lvl = led[("global", img, a)][0]
        else:
            lvl = "code" if names else "unnamed"
        globs[lvl] += 1
    funcs["unused"] = globs["unused"] = None
    return {"functions": funcs, "struct fields": fields, "globals": globs}


def _verified_guard():
    """Every ledger row names the exact name it vouches for (column 6). A name that no longer matches
    has been overridden without its evidence: list them. Renaming one on purpose means updating its
    ledger row in the same commit, with the evidence that replaces the old one."""
    led, bad = _verified_ledger(), []
    fields = {key: f"{st}.{name}" for st, key, name in _header_fields()}
    funcs = {}
    for img in images():
        for key in _segment_keys(img):
            try:
                select_image(key)
            except SystemExit:
                continue
            for a, p in src_by_addr().items():
                funcs[(key, f"{a:08X}")] = re.sub(r"_[0-9A-F]{8}$", "", p.stem)
            for vram in _handwritten(key):      # handwritten assembly is named by its .s file, as in the progress grid
                hs = sorted((ROOT / image_by_key(key)["src"]).rglob(f"*{vram:08X}.s"))
                if hs:
                    funcs[(key, f"{vram:08X}")] = re.sub(r"_?[0-9A-F]{8}$", "", hs[0].stem) or hs[0].stem
    globs = _global_symbols()
    for (kind, image, key), (level, want, ev) in sorted(led.items()):
        if not want:
            continue
        if kind == "field" and key not in fields and "." in want:
            # a member of a nested union/struct: its path is the key (Struct.u.stunClub.outer)
            st, *path = key.split(".")
            body = re.search(r"typedef struct \w*\s*\{(.*?)\n\}\s*" + st + ";",
                             "\n".join(h.read_text() for h in (ROOT / "include").glob("*.h")), re.S)
            ok = bool(body and path and all(re.search(r"\b" + re.escape(n) + r"\b", body.group(1)) for n in path))
            have = want if ok else None
        elif kind == "field":
            have = fields.get(key)
            ok = have == want
        elif kind == "func":
            have = funcs.get((image, key))
            ok = have == want
        else:
            have = ",".join(sorted(globs.get((image, key), ()))) or None
            ok = want in globs.get((image, key), ())
        if not ok:
            bad.append(f"{kind} {image} {key}: ledger vouches for {want!r} ({level}: {ev}), source now has {have!r}")
    return bad


def _verified_svg(rows):
    track_x, row_h, top = 112, 22, 30
    height = top + row_h * len(rows) + 30
    tot = {l: sum(r[l] for r in rows.values()) for l in V_LEVELS}
    allv = sum(tot.values())
    proven = sum(tot[l] for l in V_PROVEN)
    svg = _svg_open(BAR_W, height, "names verified")
    svg.append(f'<text x="0" y="15">names verified · {proven:,} / {allv:,} · {_pct(proven, allv)}</text>')
    svg.append(f'<text x="{BAR_W}" y="15" text-anchor="end" class="sub">'
               f'{tot["game"]:,} in game · {tot["source"]:,} outside source · {tot["codeproof"]:,} by code</text>')
    for i, (label, r) in enumerate(rows.items()):
        y = top + i * row_h
        total = sum(r[l] for l in V_LEVELS)
        svg.append(f'<text x="0" y="{y + 14}" class="mono">{label}</text>')
        svg += _bar(f"v{i}", track_x, y + 5, BAR_W - track_x - 160, 10,
                    [(r[l], total, V_COLOUR[l]) for l in V_LEVELS])
        good = sum(r[l] for l in V_PROVEN)
        svg.append(f'<text x="{BAR_W}" y="{y + 14}" text-anchor="end">{_pct(good, total)}</text>')
        svg.append(f'<text x="{BAR_W - 58}" y="{y + 14}" text-anchor="end" class="sub">'
                   f'{good:,} / {total:,}</text>')
    x, ly = 0, top + row_h * len(rows) + 12
    for l in V_LEVELS:
        fill = V_COLOUR[l] or "none"
        stroke = ' stroke="#80808099"' if not V_COLOUR[l] else ""
        svg.append(f'<rect x="{x}" y="{ly}" width="10" height="10" rx="2" fill="{fill}"{stroke}/>')
        svg.append(f'<text x="{x + 15}" y="{ly + 9}" class="sub">{V_LABEL[l]}</text>')
        x += 15 + int(len(V_LABEL[l]) * 6.3) + 14
    svg.append("</svg>")
    return "\n".join(svg) + "\n"


def cmd_verified(args):
    """Regenerate verified.svg and the README's name-verification table (see the block comment above)."""
    saved = IMAGE_KEY
    bad = _verified_guard()
    select_image(saved)
    if bad:
        print("verified: names the ledger vouches for were changed without updating it:", file=sys.stderr)
        for b in bad:
            print("  " + b, file=sys.stderr)
        sys.exit(1)
    rows = _verified_counts()
    Path(args.out).write_text(_verified_svg(rows))
    head = ["| names | proven in game | outside source | proven by code | seen running | code reading only | unnamed "
            "| verified | never referenced |",
            "|---|---|---|---|---|---|---|---|---|"]
    body = []
    for label, r in rows.items():
        total = sum(r[l] for l in V_LEVELS)
        unused = "–" if r.get("unused") is None else f"{r['unused']:,}"
        body.append(f"| {label} | {r['game']:,} | {r['source']:,} | {r['codeproof']:,} | {r['seen']:,} | {r['code']:,} "
                    f"| {r['unnamed']:,} | **{_pct(sum(r[l] for l in V_PROVEN), total)}** | {unused} |")
    block = (VERIFY_BEGIN + "\n![Names verified](verified.svg)\n\n" + "\n".join(head + body) + "\n" + VERIFY_END)
    readme_path = ROOT / "README.md"
    readme = readme_path.read_text()
    if VERIFY_BEGIN in readme:
        h, rest = readme.split(VERIFY_BEGIN, 1)
        readme = h + block + rest.split(VERIFY_END, 1)[1]
    else:
        readme = readme.replace("Click a file for a map of every function in it.\n" + GRID_END,
                                "Click a file for a map of every function in it.\n" + GRID_END
                                + "\n\n### Names verified\n\n" + block, 1)
    readme_path.write_text(readme)
    for label, r in rows.items():
        print(f"verified {label}: " + ", ".join(f"{l} {r[l]:,}" for l in V_LEVELS)
              + (f", never used {r['unused']:,}" if r.get("unused") is not None else ""))


# ==============================================================================
# build-disc: playable disc image with the built EXE injected
# ==============================================================================

GAME_DIR = ROOT / "Ape Escape (Europe)"
SRC_BIN = GAME_DIR / "Ape Escape (Europe).bin"
BUILT_EXE = BUILD / "SCES_015.64"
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
    p.add_argument("--all", action="store_true",
                   help="also extract every non-boot image listed in "
                        "tools/images.json (the overlays), by LBA and size")
    p.set_defaults(fn=cmd_extract_disc)

    p = sub.add_parser("image-vars")
    p.add_argument("image", nargs="?", default="main")
    p.set_defaults(fn=cmd_image_vars)

    p = sub.add_parser("image-keys")
    p.set_defaults(fn=cmd_image_keys)

    p = sub.add_parser("bns-segments")
    p.set_defaults(fn=cmd_bns_segments)

    p = sub.add_parser("bns-carve")
    p.add_argument("--image", required=True,
                   help="bns.<OFFSET>, e.g. bns.000000")
    p.set_defaults(fn=cmd_bns_carve)

    p = sub.add_parser("disasm")
    p.add_argument("--image", default="main",
                   help="which code image to disassemble, by tools/images.json "
                        "key (default main -- note that overwrites asm/800.s; "
                        "normally asm-regen rebuilds a dump from its layout instead)")
    p.add_argument("--verify", action="store_true",
                   help="prove the dump reassembles to the original bytes")
    p.set_defaults(fn=cmd_disasm)

    for name, fn, text in (("asm-layout", cmd_asm_layout, "capture"),
                           ("asm-regen", cmd_asm_regen, "rebuild")):
        p = sub.add_parser(name)
        g = p.add_mutually_exclusive_group()
        g.add_argument("--image", help=f"image key whose dump to {text}")
        g.add_argument("--all", action="store_true", help="every image with a layout")
        p.set_defaults(fn=fn)
    p = sub.add_parser("asm-sync")
    p.set_defaults(fn=cmd_asm_sync)

    p = sub.add_parser("src-layout")
    p.add_argument("--dry-run", action="store_true", help="list the moves only")
    p.set_defaults(fn=cmd_src_layout)

    p = sub.add_parser("expand-macros")
    p.add_argument("--gp", action="store_true",
                   help="a -G8 unit: spell out stores to symbols of unknown size")
    p.set_defaults(fn=cmd_expand_macros)

    p = sub.add_parser("reorder-epilogue")
    p.set_defaults(fn=cmd_reorder_epilogue)

    p = sub.add_parser("sink-restores")
    p.set_defaults(fn=cmd_sink_restores)

    p = sub.add_parser("dbr-epilogue")
    p.set_defaults(fn=cmd_dbr_epilogue)

    p = sub.add_parser("maspsx-label-nop")
    p.set_defaults(fn=cmd_maspsx_label_nop)

    p = sub.add_parser("stabs-fixup")
    g = p.add_mutually_exclusive_group(required=True)
    g.add_argument("--hide", action="store_true",
                   help="after cc1: rename debug labels out of maspsx's way and "
                        "park the stabs at the end of the unit")
    g.add_argument("--show", dest="hide", action="store_false",
                   help="before the assembler: turn the debug labels into symbol "
                        "assignments so they cannot cost delay slots")
    p.set_defaults(fn=cmd_stabs_fixup)

    p = sub.add_parser("cc-config")
    p.add_argument("--assembler", action="store_true",
                   help="print the assembler family (gas, gas-ep, maspsx or maspsx-ep), its -G flag "
                        "and any pinned pipeline flags (dbr-epilogue, sink-restores, expand-div) "
                        "instead of compiler flags")
    p.add_argument("name", nargs="?",
                   help="print just this function's config (default: every src/ unit)")
    p.set_defaults(fn=cmd_cc_config)

    p = sub.add_parser("gen-link")
    p.add_argument("units", nargs="*",
                   help="compiled C units (.mas.s). An image with no C matches "
                        "yet links entirely from asm, so this may be empty")
    p.set_defaults(fn=cmd_gen_link)

    p = sub.add_parser("check-c")
    p.add_argument("--all-images", action="store_true",
                   help="check every production C source instead of the selected image")
    p.set_defaults(fn=cmd_check_c)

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
    p.add_argument("--outdir", default=None,
                   help="default: the selected image's per-function dump dir")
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
    p.add_argument("--jobs", type=int, default=6,
                   help="concurrent Mizuchi pipelines per pass (default 6; 1 keeps the live UI)")
    p.add_argument("--models", default="claude-opus-5",
                   help="escalation tiers, comma-separated model[:maxRetries]; each tier only "
                        "attempts what the previous one missed (retries default to mizuchi.yaml's). "
                        "Default is Opus alone — see the README on why the cheap-first tier was "
                        "dropped")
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

    p = sub.add_parser("jtbl-recover")
    p.set_defaults(fn=cmd_jtbl_recover)

    p = sub.add_parser("mizuchi-merge")
    p.set_defaults(fn=cmd_mizuchi_merge)

    p = sub.add_parser("psyq-match")
    p.add_argument("--image", default="main",
                   help="which code image to match, by tools/images.json key "
                        "(main, mini1, mini2, mini3, bns; default main). Every "
                        "image statically links its own copy of the SDK, so "
                        "each has to be matched separately; results for a "
                        "non-main image go to tools/psyq_names.<key>.json")
    p.add_argument("--libs", default=os.environ.get(
        "PSYQ_LIBS", str(Path.home() / "ape-tools" / "psyq" / "v45" / "LIB")),
        help="Psy-Q SDK LIB directory (default: ~/ape-tools/psyq/v45/LIB, "
             "the 4.5 set the game's libraries match)")
    p.add_argument("--region-only", action="store_true",
                   help="only search the contiguous lib region at "
                        "PSYQ_LIB_RANGE, as the original pass did, instead of "
                        "every undecompiled function in the image")
    p.add_argument("--include-matched", action="store_true",
                   help="also search addresses already decompiled into src/, "
                        "which the normal pass skips so a module is never "
                        "relinked over hand-written C. Use for discovery: it "
                        "finds SDK modules hiding behind early hand-matches "
                        "and reports which C files block each one. Pair with "
                        "--dry-run")
    p.add_argument("--dry-run", action="store_true",
                   help="report findings without writing psyq_names.json / "
                        "psyq_link.json")
    p.set_defaults(fn=cmd_psyq_match)

    p = sub.add_parser("psyq-funcs")
    p.add_argument("--image", action="append",
                   help="image key (main, mini1-3, bns, bns.<OFFSET>, all); "
                        "repeatable, default all")
    p.add_argument("--libs", default=str(Path.home() / "ape-tools" / "psyq"
                                         / "v45" / "LIB"))
    p.add_argument("--dry-run", action="store_true",
                   help="report findings without writing the psyq files")
    p.set_defaults(fn=cmd_psyq_funcs)

    p = sub.add_parser("usa-symbols")
    p.add_argument("ram_map",
                   help="the randomiser's worlds/apeescape/RAMAddress.py")
    p.add_argument("usa_exe",
                   help="SCUS_944.23 from the USA disc (ape.py extract-disc)")
    p.add_argument("--max-gap", type=lambda s: int(s, 0), default=0x2000,
                   help="widest span between two observed address pairs that "
                        "still counts as one relocated object (default 0x2000)")
    p.add_argument("--dry-run", action="store_true",
                   help="report coverage without writing "
                        "tools/archipelago_ram.json")
    p.set_defaults(fn=cmd_usa_symbols)

    p = sub.add_parser("progress")
    p.add_argument("--out", default=str(ROOT / "progress.svg"))
    p.set_defaults(fn=cmd_progress)

    p = sub.add_parser("verified")
    p.add_argument("--out", default=str(ROOT / "verified.svg"))
    p.set_defaults(fn=cmd_verified)

    p = sub.add_parser("field-uses")
    p.set_defaults(fn=cmd_field_uses)

    p = sub.add_parser("build-disc")
    p.set_defaults(fn=cmd_build_disc)

    args = ap.parse_args()
    # $APE_IMAGE selects which code image every geometry-reading subcommand
    # works on, the same way $APE_BUILD moves the build tree. build.sh exports
    # it; psyq-match and disasm take an explicit --image instead, since they
    # are run by hand against one image at a time.
    # The commands that run before asm/ has been generated (a fresh checkout
    # has no dumps) never select an image: selecting one needs its dump.
    if args.cmd in ("image-vars", "image-keys", "extract-disc", "asm-sync", "asm-regen", "asm-layout"):
        pass
    elif (getattr(args, "image", None) is None
            or args.cmd not in ("psyq-match", "disasm", "bns-carve")):
        select_image(os.environ.get("APE_IMAGE", "main"))
    args.fn(args)


if __name__ == "__main__":
    main()
