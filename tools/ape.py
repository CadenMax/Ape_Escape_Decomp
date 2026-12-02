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
inherited $APE_IMAGE). Overlay output
is kept separate from the main EXE's: every image builds into its own $APE_BUILD.
  bns-segments                        split KKIIDDZZ.BNS into its ~50 overlays
                                      and recover each one's load address from
                                      its own jal targets -> tools/bns_segments.json
                                      (overlays too small for that test take an
                                      address measured in PCSX-Redux, listed in
                                      BNS_RUNTIME_LOADS: confidence 'runtime')
  bns-carve --image bns.<OFFSET>      carve one KKIIDDZZ.BNS overlay out of the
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
                                      line from the disc bytes) are committed;
                                      a function spimdisasm's whole-image run
                                      prints as data takes its text from a run
                                      of its own bytes (the layout's "own"
                                      list)
  asm-layout --image KEY | --all      capture a dump into its layout
  asm-regen --image KEY | --all       rebuild a dump from its layout, dropping
                                      uncaptured edits
  src-layout [--dry-run]              move every src/ file to the folder
                                      tools/images.json + tools/src_layout.json
                                      give it (subsystem folders by name prefix,
                                      named BNS overlay folders) and rewrite every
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
                                      one line per src/**/*.c unit (build.sh
                                      reads this; a multi-function file's
                                      functions must all resolve to one
                                      config, else it names the conflict);
                                      audited assignment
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
  check-c [--all-images]              reject new explicit asm/register bindings, stale func_
                                      names, and function declarations that differ from
                                      the definition in the same image (unless a comment
                                      starting "// Declared as " sits directly above);
                                      then runs check-data on the same images
  check-data [--all-images]           the data checks, from the linked build (build.sh runs
                                      it after report-diff, `build.sh all` across images):
                                      a C data object pointed into off its elements or
                                      mid-string (interior), one that stops before its
                                      string/text/table ends or is read past its end
                                      (truncated; also behind the dump's own labels when
                                      a subscript mask or guard, a string or the element
                                      pattern goes on; a constant index past its end, or a
                                      sentinel loop none of its elements stops), a one-
                                      element array indexed with a variable (one), a pointer
                                      entry or code that reaches another object through the
                                      wrong name, also before its start (`X[-1]`) (named),
                                      a guard, mask or pointer walk that takes it past its
                                      end into .bss, a named neighbour or a pointer target
                                      (overread; indexes compared in bytes, in the element
                                      type the code reads, guards read by polarity); a real
                                      exception is a `//` comment above the definition
                                      starting with the check's phrase (DATA_EXCEPTIONS:
                                      "// Ends here: ", "// Pointed into: ", "// Reads past
                                      its end: ", ...)
  units                               build.sh's compile list, `<key> <source>
                                      <dir>`; a file whose functions need
                                      different configs is compiled in parts,
                                      <stem>.v1.c ... written to build/gen
  gen-link <unit.mas.s ...>           generate split asm + linker script + map
                                      (one section per function, so a unit may
                                      define several: a multi-function file's
                                      definitions must be in address order,
                                      back to back in the image, and exactly
                                      the functions cc1 emitted)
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
                                      (an `alabel .L<ADDR>` inside a span C now
                                      defines stays as an alias of func_<ADDR>,
                                      for asm that still jumps to it)
                                      (data a unit defines -- globals, string
                                      literals, .comm/.lcomm -- gets one
                                      section per object, placed at the address
                                      its name carries, a literal's measured
                                      from the original's pointer word or the
                                      function's own %lo reference in the dump;
                                      its bytes leave the dump, a cut inside a
                                      dump line keeps the line's other bytes as
                                      .byte; .bss past the file end is NOLOAD)
                                      (a dump chunk that opens off a word
                                      boundary, after a 2-aligned C object,
                                      ends at the next word and the rest is a
                                      chunk of its own, so the labels after it
                                      stay word-aligned for the assembler)
  data-init [NAME ...] [--owner NAME=FILE] [--bss-end ADDR] [--write]
                                      turn the image's `extern D_...` globals
                                      into definitions in the file that owns
                                      them, initialised from the original bytes
                                      and shaped by clang's view of the type
                                      (strings, arrays, structs, pointers to
                                      named functions/globals or to text as a
                                      string literal); reports what it leaves
                                      extern and why; --bss-end also defines
                                      uninitialised globals past the file end
                                      (--bss-end: main 80100000, minigames
                                      80200000, overlays 80146000);
                                      --extern-targets names a pointer's
                                      unnamed data target as extern D_<ADDR>[];
                                      a .c with no function is a data-only unit
  gen-undefined                       stdin(nm)->stdout linker defs for external syms (address-named, or SDK names via psyq_names)
  report-diff <built> <orig> <map>    hash verdict + per-function diff report;
                                      the built file must also equal the retail
                                      hashes in tools/image_hashes.json
  image-hashes [--write]              check orig/ and the disc dump against
                                      tools/image_hashes.json (SHA-1 + SHA-256);
                                      --write regenerates it from them
  psyq-match [--image KEY]            identify the Psy-Q lib region against
                                      SDK 4.5 objects with a relink proof;
                                      --image targets an overlay (mini1/2/3,
                                      bns), which link their own copy of the
                                      SDK; the header-less bns solves each
                                      placement's load address out of its own
                                      jal sites instead of being given one;
                                      writes psyq_names.json (grid tooltips)
                                      + psyq_link.json (gen-link relinks
                                      those modules from the SDK objects at
                                      build time, a BNS overlay its rows of
                                      psyq_link.bns.json; one that also holds
                                      decompiled C stays asm, shown as Psy-Q
                                      asm); a placement must start a
                                      function (candidate start, or after a
                                      jump + delay slot + padding), never sit
                                      inside one; --include-matched --dry-run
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
                                      (a `function` object), which gen-link
                                      and progress then treat as SDK-linked
                                      like any module
  verified                            maintainers only (reads the local evidence tree, which is
                                      not shipped; build.sh skips it without one): the README
                                      "Names verified" table and its chart: every
                                      function / struct field / global by its strongest name
                                      evidence (proven in game, outside source, seen running,
                                      code only, unnamed), from the name ledger and the scene
                                      coverage files (VERIFIED_TSV, COVERAGE_DIR); an unnamed
                                      field no code references is counted apart (never referenced)
                                      ; an overlay global in a shared header counts under its users' images
                                      ; functions: every C function by image + address, including one
                                      inside a span the disassembler merged with the one before it
  field-uses                          maintainers only, like verified: writes FIELD_USES_TSV,
                                      every (struct, field) some C file reads or writes by name,
                                      from clang's AST (build.sh runs it before verified when
                                      clang is installed and the evidence tree exists)
  progress                            maintainers only (build.sh runs it where the evidence tree
                                      exists): regenerate the README's progress table and the
                                      per-image grid pages (GRID_DIR/<image>.md). Every image
                                      is read from its OWN disassembly (asm-sync) and
                                      psyq_link file, so one run draws all five
                                      and the output does not depend on
                                      $APE_IMAGE. Percentages count GAME code
                                      only -- Psy-Q SDK functions are linked
                                      from Sony's objects, not decompiled, and
                                      are reported in their own column, and
                                      so is handwritten asm (crt0/COP0 and the
                                      FMV decompressor, listed in
                                      tools/handwritten_asm.json). SDK code
                                      assembled from the dump (a module gen-link
                                      does not relink) is counted as "built
                                      from the dump". The
                                      per-function grids (hover for name,
                                      matched cells link to their src/ file)
                                      live in GRID_DIR because five
                                      grids is ~560 KB of markup and GitHub
                                      stops rendering a file past 512 KB
  build-disc                          playable disc image with the built EXE injected

Compatible with Python 3.9 (system python on macOS).
"""
import argparse
import bisect
import collections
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
    # of separately-loaded overlays), so it is written without the magic check.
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

# cc1 may comment a move (`move $sp,$fp  # sp not trusted here`, the epilogue of a
# frame-pointer function); the comment is dropped with the expansion
RE_MOVE = re.compile(r"^(\s*)move\t(\$\w+),(\$\w+)\s*(?:#.*)?$")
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
    reads a div result directly, while main, mini3 and the BNS
    overlays do (9 matched main units), so it is per image: images.json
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
    disc none is closer than two slots. GNU as 2.42 pads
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
    There are 33 such sites in MINI1/MINI2, every one nop-after-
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
    func_80049614's `sw`, func_80068C20's `addu`). GNU as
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
# those functions byte for byte (mini3 80105014, 80101768, 80105184,
# 801042A8). Pinned per function as `assembler: maspsx-ep`. `gas-ep` is the
# same rewrite followed by the gas pipeline (expand-macros + GNU as), which
# fills nothing into a reorder-mode `j $31` either: mini3 80112894 matches only
# as nosplit + gas-ep -- plain nosplit leaves 2 words off, maspsx-ep 13.
# The stack adjust is an immediate up to 32 KB; a bigger frame
# pops with a register cc1 loaded just above (`addu $sp,$sp,$12`), so the
# operand may be either (mini3 80101B8C).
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
# was added (it is what mini3 80105CDC needs under maspsx-ep and 80112570
# under nosplit + gas).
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
# and main put it BEFORE the label (all 26 BNS/MINI3 sites), as GNU as does --
# which is why only the gas side needed
# images.json "load_nop_after_label". The difference is one word inside the
# function but moves every jump to that label: bns.021800 func_801375B4 and
# its siblings bns.02D000 / bns.01D800 func_80136208 match word for word
# under maspsx except for their `j` targets. On images without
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
# Example: mini3 80114418 (2.7.2 -O2 -G8 -fno-delayed-branch + GNU as).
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
    (mini3 func_80110D90). The one reorder-mode instruction
    between such a block and a reorder-mode branch is fenced in its own
    noreorder block here: gas never moves a noreorder instruction (fixed_p)
    and still pads any hazard it leaves for the branch. A label anywhere in
    between already stops the swap under both assemblers, so it ends the
    match. Global, not a pin: it rewrites the text of 107 of the 2,765
    matched gas-family units (mostly where the branch reads the instruction's
    result, so 2.42 could not swap it either) and every image -- main,
    mini1/2/3 and all 43 BNS segments -- stays byte-identical."""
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
    (bns.027800 func_8013606C). Every other load-use store in a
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
# 800.s parsing (shared by gen-link, cc-config and progress)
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

    src/ has one directory per code image on the disc (src/game for the boot
    EXE, src/overlays and src/minigames/ski_kidz_racing..3 for the overlays -- see tools/images.json).
    Scoping to one image is what keeps a MINI3 unit out of the main EXE's build
    once overlay work starts: every unit's address decides where it links, and
    the overlays load at 0x80100000, inside no main-EXE span.

    For the main EXE, loose .c files sitting directly under src/ are also picked
    up, so a file placed there is never silently left out of the build."""
    img_dir = ROOT / "src" / image_by_key(IMAGE_KEY)["src"].split("/", 1)[1]
    out = list(img_dir.rglob("*.c")) if img_dir.exists() else []
    if IMAGE_KEY == "main":
        out += [p for p in (ROOT / "src").glob("*.c")]
    return sorted(out)


# A C unit may define SEVERAL functions (a multi-function file, like the
# developers' own translation units: src/game/gadgets/projectile.c). Every
# function definition keeps its _XXXXXXXX name, so the addresses come from the
# definitions inside the file, never from the file name; a one-function file
# named <Name>_<ADDR>.c is just the one-entry case. `static inline` helpers
# (addp, setquad, an inlined copy of a matched function) are left out: cc1 never
# emits them as functions of their own. gen-link checks this list against the
# `.ent` names cc1 actually wrote, so a parser miss fails the build loudly.
_C_SKIP_RE = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
_C_IDENT_RE = re.compile(r"[A-Za-z_]\w*")
_C_NOT_FUNCS = {"__attribute__", "__attribute", "asm", "__asm", "__asm__",
                "sizeof", "typeof", "__typeof__"}


@functools.lru_cache(maxsize=None)
def _c_function_defs(text):
    """Names of the non-inline functions DEFINED at file scope in C source
    `text`, in source order: an identifier, its parenthesised parameter list,
    then `{` (or K&R parameter declarations and `{`), at brace depth 0."""
    return tuple(d["name"] for d in _c_function_spans(text))


def _c_function_spans(text):
    """_c_function_defs with offsets into `text`: per definition its `start`
    (first character of its declaration specifiers), `open` (the `(` of its
    parameter list), `close` (the matching `)`), `end` (one past the body's
    `}`) and `kr` (K&R parameter declarations)."""
    blank = lambda m: re.sub(r"[^\n]", " ", m.group(0))
    t = _C_SKIP_RE.sub(blank, text.replace("\\\n", "  "))
    t = re.sub(r"^[ \t]*#.*$", blank, t, flags=re.M)       # preprocessor lines
    out, depth, i, n = [], 0, 0, len(t)
    pending, pending_kr, decl_start, cur = None, False, 0, None
    while i < n:
        c = t[i]
        if c == "{":
            if depth == 0 and pending:
                cur = pending_span
                out.append(cur)
            pending = None
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                if cur is not None:
                    cur["end"], cur = i + 1, None
                decl_start = i + 1
        elif depth:
            pass
        elif c == ";":
            if not (pending and pending_kr):     # K&R `int a;` keeps it open
                pending = None
                decl_start = i + 1
        elif c == "=":
            pending = None
        else:
            m = _C_IDENT_RE.match(t, i)
            if m and pending is None:
                k = m.end()
                while k < n and t[k].isspace():
                    k += 1
                if k < n and t[k] == "(":
                    d, q = 0, k
                    while q < n:
                        d += {"(": 1, ")": -1}.get(t[q], 0)
                        if d == 0:
                            break
                        q += 1
                    r = q + 1
                    while r < n and t[r].isspace():
                        r += 1
                    nxt = t[r] if r < n else ""
                    # `{` = a definition; an identifier = K&R parameter
                    # declarations before the body; `;` `,` `(` `)` `=` = a
                    # prototype, a declarator list or a function pointer
                    if m.group(0) in _C_NOT_FUNCS:
                        pass                 # __attribute__((packed)) etc.
                    elif nxt == "{" or ((w := _C_IDENT_RE.match(t, r))
                                        and w.group(0) not in _C_NOT_FUNCS):
                        specs = t[decl_start:i]
                        if not re.search(r"\b(?:inline|__inline|__inline__)\b", specs):
                            pending, pending_kr = m.group(0), nxt != "{"
                            lead = len(specs) - len(specs.lstrip())
                            pending_span = {"name": pending, "start": decl_start + lead,
                                            "open": k, "close": q, "kr": pending_kr}
                    i = q + 1
                    continue
                i = m.end()
                continue
        i += 1
    return out


def unit_functions(path):
    """The address-named functions a src/ unit defines, in source order: every
    non-inline definition in a .c file whose name ends in _XXXXXXXX, or the
    file's own stem for a handwritten .s unit."""
    path = Path(path)
    if path.suffix != ".c":
        return [path.stem] if addr_in_name(path.stem) is not None else []
    return [d for d in _c_function_defs(path.read_text(errors="replace"))
            if addr_in_name(d) is not None]


def src_funcs_by_addr():
    """VRAM address -> (function name, src/**/*.c path) for every function
    every unit of the selected image defines. Keyed on the address suffix of
    the DEFINITION, so renaming a function (func_800975E4 ->
    Lamp_CountGlobalMonkeys_800975E4) or merging it into a multi-function file
    never makes it look unmatched to the grid, psyq-match or `verified`."""
    out = {}
    for p in src_files():
        for name in unit_functions(p):
            a = addr_in_name(name)
            if a in out and out[a][1] != p:
                sys.exit(f"src: 0x{a:08X} is defined in both "
                         f"{out[a][1].relative_to(ROOT)} and {p.relative_to(ROOT)}")
            out[a] = (name, p)
    return out


def src_by_addr():
    """VRAM address -> src/**/*.c path (see src_funcs_by_addr)."""
    return {a: p for a, (_n, p) in src_funcs_by_addr().items()}


def src_func_name(path, addr):
    """The name the function at `addr` carries in src/ unit `path`: its
    definition's name in a multi-function file, else the file's stem."""
    for name in unit_functions(path) if path is not None else ():
        if addr_in_name(name) == addr:
            return name
    return path.stem if path is not None else None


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

# ---- data a C unit defines -------------------------------------------------
# cc1 writes a file's initialised globals into `.data` (`.rdata` when const,
# `.sdata` when small under -G8), its string literals into `.rdata` as $LC<n>,
# and its uninitialised globals as `.comm` / `.lcomm`. A unit's data is placed
# the way its functions are: every object gets a section of its own
# (`.data.<name>`, `.rodata.<name>`, `.sdata.<name>`, `.bss.<name>`, ...) that
# the linker script puts at the object's original address, with the same
# end-address ASSERT, and gen-link drops those bytes from the asm dump. The
# address comes from the name, as for every symbol (D_800A38D0_cardSysName);
# a string literal has no name, so its address is MEASURED: a literal a data
# object points at is wherever the original image's pointer word says, and a
# literal a function uses is wherever that function's own address reference in
# the asm dump points (the n-th %lo / %gp_rel of the C function and the n-th of
# its span in the dump are the same instruction, since the code is byte-
# identical). Anything that cannot be placed fails the build loudly.
DATA_SECTIONS = {"data": "data", "rdata": "rodata", "rodata": "rodata",
                 "sdata": "sdata", "sbss": "sbss", "bss": "bss"}
RE_DATA_SECTION = re.compile(
    r"^\s*(?:\.(data|rdata|sdata|sbss|bss)|\.section\s+\.(data|rodata|rdata|sdata|sbss|bss))\s*(?:,.*)?$")
RE_TEXT_SECTION = re.compile(r"^\s*(?:\.text|\.section\s+\.text)\s*(?:,.*)?$")
RE_DATA_LABEL = re.compile(r"^([A-Za-z_.$][\w.$]*):\s*(?:#.*)?$")
RE_COMM = re.compile(r"^\s*\.(comm|lcomm)\s+([\w.$]+)\s*,\s*(\d+)")
RE_GLOBL = re.compile(r"^\s*\.glob(?:a)?l\s+([\w.$]+)")
RE_LITERAL = re.compile(r"^\$LC\d+$")
# the gen-undefined rule: an address, optionally followed by a readable suffix
RE_DATA_NAME_ADDR = re.compile(r"_([0-9A-Fa-f]{8})(?:_[A-Za-z]\w*)?$")
RE_ADDR_REF = re.compile(r"%(?:lo|gp_rel)\(([^)]+)\)")
RE_MACRO_REF = re.compile(
    r"^\s*(?:la|lb|lbu|lh|lhu|lw|lwl|lwr|sb|sh|sw|swl|swr|lwc2|swc2|ulw|usw|ulh|ulhu|ush)"
    r"\s+\$\w+\s*,\s*(\$LC\d+|[A-Za-z_.][\w.$]*)\s*([+-]\s*(?:0x[0-9A-Fa-f]+|\d+))?"
    r"\s*(?:\(\$\w+\))?\s*(?:#.*)?$")
DATA_SIZES = {"word": 4, "gpword": 4, "float": 4, "half": 2, "short": 2,
              "hword": 2, "byte": 1, "double": 8, "dword": 8}


def data_name_addr(name):
    """The address a data symbol's name carries (D_800A38D0, D_800A38D0_cardSysName), or None."""
    m = RE_DATA_NAME_ADDR.search(name)
    return int(m.group(1), 16) if m else None


def _ascii_len(s):
    """Bytes the assembler emits for the body of a .ascii string."""
    n = i = 0
    while i < len(s):
        if s[i] == "\\" and i + 1 < len(s):
            i += 1
            if s[i] in "01234567":
                j = i
                while j < len(s) and j - i < 3 and s[j] in "01234567":
                    j += 1
                i = j
            elif s[i] == "x":
                i += 1
                while i < len(s) and s[i] in "0123456789abcdefABCDEF":
                    i += 1
            else:
                i += 1
        else:
            i += 1
        n += 1
    return n


def _sym_term(t):
    """`sym`, `sym+4`, `sym - 0x10` -> (sym, addend); a plain number -> (None, value)."""
    t = t.strip()
    m = re.match(r"^(-?(?:0x[0-9A-Fa-f]+|\d+))$", t)
    if m:
        return None, int(m.group(1), 0)
    m = re.match(r"^(\$LC\d+|[A-Za-z_.][\w.$]*)\s*(?:([+-])\s*(0x[0-9A-Fa-f]+|\d+))?$", t)
    if not m:
        return t, 0
    add = int(m.group(3), 0) if m.group(3) else 0
    return m.group(1), -add if m.group(2) == "-" else add


def _data_line(line):
    """(bytes, [(offset, symbol, addend)]) for one data directive, or None if
    the line emits nothing (a comment, a blank, a directive without bytes)."""
    m = re.match(r'^\s*\.(ascii|asciiz)\s+"((?:\\.|[^"\\])*)"', line)
    if m:
        return _ascii_len(m.group(2)) + (m.group(1) == "asciiz"), []
    m = re.match(r"^\s*\.(\w+)\s*(.*?)\s*(?:#.*)?$", line)
    if not m:
        return None
    op, arg = m.group(1), m.group(2)
    if op in ("space", "skip"):
        return int(arg.split(",")[0], 0), []
    if op not in DATA_SIZES:
        return None
    size, refs = 0, []
    for item in arg.split(","):
        sym, add = _sym_term(item)
        if sym is not None and op in ("word", "gpword"):
            refs.append((size, sym, add))
        size += DATA_SIZES[op]
    return size, refs


def scan_c_unit(path):
    """What a compiled unit (its assembler-ready .mas.s) defines outside its
    functions, and every function's address references in order.

    -> (objects, funcrefs): objects = [{name, kind, size, refs, comm}] in
    output order, kind one of data/rodata/sdata/bss/sbss (`.comm`/`.lcomm`
    are bss, with comm=True/False for global/local), refs = the `.word sym`
    entries as (offset, sym, addend); funcrefs = {function: [(sym, addend)]},
    one entry per %lo / %gp_rel operand or assembler macro with a symbol
    operand (`la $4,$LC0`, `lw $2,sym`), the instructions that carry an
    address's low half."""
    objects, funcrefs = [], {}
    in_func, sect, cur = None, "text", None
    for line in path.read_text().splitlines():
        m = re.match(r"^\s*\.ent\s+(\S+)", line)
        if m:
            in_func, cur = m.group(1), None
            funcrefs.setdefault(in_func, [])
            continue
        if in_func is not None:
            if re.match(r"^\s*\.end\s+(\S+)", line):
                in_func = None
                continue
            refs = RE_ADDR_REF.findall(line)
            if refs:
                funcrefs[in_func] += [_sym_term(r) for r in refs]
            else:
                m = RE_MACRO_REF.match(line)
                if m:
                    funcrefs[in_func].append(_sym_term(m.group(1) + (m.group(2) or "")))
            continue
        m = RE_COMM.match(line)
        if m:
            objects.append({"name": m.group(2), "kind": "bss", "size": int(m.group(3)),
                            "refs": [], "comm": m.group(1) == "comm"})
            cur = None
            continue
        m = RE_DATA_SECTION.match(line)
        if m:
            sect, cur = DATA_SECTIONS[m.group(1) or m.group(2)], None
            continue
        if RE_TEXT_SECTION.match(line):
            sect, cur = "text", None
            continue
        if sect == "text":
            continue
        if RE_ALIGN.match(line):
            cur = None
            continue
        m = RE_DATA_LABEL.match(line)
        if m:
            cur = {"name": m.group(1), "kind": sect, "size": 0, "refs": [], "comm": None}
            objects.append(cur)
            continue
        d = _data_line(line)
        if d is None or d[0] == 0:
            continue
        if cur is None:
            sys.exit(f"gen-link: {path.name} emits {sect} bytes outside any object: {line.strip()}")
        cur["refs"] += [(cur["size"] + o, s, a) for o, s, a in d[1]]
        cur["size"] += d[0]
    return objects, funcrefs


def _orig_reader():
    """read(vram, n) -> the original image's bytes there (orig/<file>)."""
    data = (ROOT / "orig" / image_by_key(IMAGE_KEY)["file"]).read_bytes()
    return lambda va, n: data[va - VRAM_BASE + FILE_BASE:va - VRAM_BASE + FILE_BASE + n]


def place_unit_data(units, func_lines):
    """Where every data object the compiled units define goes.

    units: {unit path: [function names]} in build order; func_lines: {C
    function: [dump lines of its span]} (for measuring its literals).
    -> (place, items): place = {unit path: {object: (section, flags) | None}}
    for split_c_unit; items = [(start, end, unit base, section, nobits)].

    A named object sits at the address its name carries. A later part of a
    file compiled in parts (<stem>.v2 ...) repeats the file's definitions; the
    first part's copy is the one placed. A string literal ($LC<n>) is placed
    where the original points at it: from the pointer word of a placed object
    that holds it, or from the C function's n-th address reference matched to
    the n-th in its dump span. A literal nothing kept refers to is dropped; one
    that is used but cannot be measured fails the build."""
    read = _orig_reader()
    sdk = _sdk_symbol_addrs()
    gp = image_gp() is not None
    owner, place, items = {}, {}, []

    def in_image(a):
        return VRAM_BASE <= a < IMAGE_END

    def target(sym, add):
        """(address or None, in-image guess) for a C-side reference."""
        if sym is None or RE_LITERAL.match(sym):
            return None, True
        a = data_name_addr(sym)
        if a is None:
            a = sdk.get(sym)
        return (a + add if a is not None else None), (a is None or in_image(a))

    for p in units:
        base = p.name.replace(".mas.s", "")
        stem = re.sub(r"\.v\d+$", "", base)
        objects, funcrefs = scan_c_unit(p)
        if not objects:
            continue
        asg = _as_flags_for(units[p][0]) if units[p] else "-G0"
        small_ok = gp and asg == "-G8"
        pl, lit = {}, {}
        # 1. named objects
        for o in objects:
            if RE_LITERAL.match(o["name"]):
                continue
            a = data_name_addr(o["name"])
            if a is None:
                sys.exit(f"gen-link: {p.name} defines data {o['name']} whose name carries no "
                         "address (D_XXXXXXXX or D_XXXXXXXX_name); a static local or an "
                         "unnamed object cannot be placed")
            if o["name"] in owner:
                if owner[o["name"]] != stem:
                    sys.exit(f"gen-link: {o['name']} is defined in both {owner[o['name']]} and {stem}")
                pl[o["name"]] = None          # a later part's copy
                continue
            owner[o["name"]] = stem
            o["addr"] = a
            pl[o["name"]] = o
        # 2. literals from the pointer words of the placed objects
        def note(name, a, why):
            if lit.get(name, a) != a:
                sys.exit(f"gen-link: {p.name}: literal {name} measured at both 0x{lit[name]:08X} "
                         f"and 0x{a:08X} ({why}); the original has two copies -- give it a name")
            lit[name] = a
        for o in list(pl.values()):
            if not o:
                continue
            for off, sym, add in o["refs"]:
                if RE_LITERAL.match(sym):
                    w = int.from_bytes(read(o["addr"] + off, 4), "little")
                    note(sym, w - add, f"pointer at 0x{o['addr'] + off:08X}")
        # 3. literals from the functions' address references
        for fn, refs in funcrefs.items():
            if not any(s and RE_LITERAL.match(s) for s, _ in refs):
                continue
            c = [(s, a) for s, a in refs if target(s, a)[1]]
            d = []
            for ln in func_lines.get(fn, ()):
                for t in RE_ADDR_REF.findall(ln):
                    s, a = _sym_term(t)
                    m = re.search(r"([0-9A-Fa-f]{8})$", s or "")
                    if m and in_image(int(m.group(1), 16)):
                        d.append(int(m.group(1), 16) + a)
            if len(c) != len(d):
                sys.exit(f"gen-link: {fn} uses a string literal, but its {len(c)} address "
                         f"references do not line up with the {len(d)} of its span in "
                         f"{ASM_DUMP.name}; give the literal a name")
            for (s, a), dv in zip(c, d):
                if RE_LITERAL.match(s):
                    note(s, dv - a, f"{fn}")
                else:
                    t = target(s, a)[0]
                    if t is not None and t != dv:
                        sys.exit(f"gen-link: {fn}: address references do not line up with "
                                 f"{ASM_DUMP.name} ({s} is 0x{t:08X}, the dump has 0x{dv:08X}); "
                                 "give the literal a name")
        used = {s for refs in funcrefs.values() for s, _ in refs if s} | \
               {s for o in pl.values() if o for _, s, _ in o["refs"]}
        for o in objects:
            if RE_LITERAL.match(o["name"]):
                if o["name"] in lit:
                    o["addr"] = lit[o["name"]]
                    pl[o["name"]] = o
                elif o["name"] in used:
                    sys.exit(f"gen-link: {p.name}: string literal {o['name']} is used but its "
                             "address cannot be measured; give it a name")
                else:
                    pl[o["name"]] = None
        # 4. sections
        place[p] = {}
        for name, o in pl.items():
            if o is None:
                place[p][name] = None
                continue
            a, kind = o["addr"], o["kind"]
            nobits = kind in ("bss", "sbss") and a >= IMAGE_END
            # the assembler, not cc1, decides $gp: in a unit it runs with -G8, a small
            # extern was reached through $gp, so its definition must stay small data
            if kind == "bss" and small_ok and o["size"] <= 8:
                kind = "sbss"
            if kind in ("data", "rodata") and small_ok and o["size"] <= 8 and not RE_LITERAL.match(name):
                kind = "sdata"
            if kind in ("bss", "sbss") and not nobits:
                kind = "sdata" if kind == "sbss" else "data"   # zeros inside the file
            tag = f"L{a:08X}" if RE_LITERAL.match(name) else name
            sec = f".{kind}.{tag}"
            flags = '"a"' if kind == "rodata" else ('"aw", @nobits' if nobits else '"aw"')
            place[p][name] = (sec, flags)
            items.append((a, a + o["size"], base, sec, nobits))
    return place, items


def split_c_unit(path, out_path, jtbl_size=None, place=None):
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

    Data defined OUTSIDE the functions (scan_c_unit's objects: globals,
    string literals, .comm/.lcomm) goes object by object into the section
    `place` names for it ({name: (section, flags)}; None drops the object --
    a later part's copy of a file-scope definition, or a literal nothing
    kept refers to). Every object must be in `place`.
    """
    lines = path.read_text().splitlines()
    ent_names = set(re.findall(r"^\s*\.ent\s+(\S+)", path.read_text(), re.M))
    place = place or {}
    out = []
    sectioned = set()
    cur_fn = None          # function whose body we are inside
    in_func = False        # between .ent and .end
    data_sect = None       # outside functions: the data section cc1 is in
    skipping = False       # inside a dropped data object
    in_rodata = False
    rodata_seen = {}       # function -> how many .rdata blocks it has opened
    rodata_body = False
    rodata_bytes = {}      # function -> bytes of table words emitted so far

    def unplaced(name):
        sys.exit(f"gen-link: {path.name} defines {name}, which gen-link did not place")

    for line in lines:
        if not in_func and not in_rodata:
            m = RE_COMM.match(line)
            if m:
                name = m.group(2)
                if name not in place:
                    unplaced(name)
                if place[name] is not None:
                    sec, flags = place[name]
                    out.append(f"\t.section {sec}, {flags}")
                    if m.group(1) == "comm":
                        out.append(f"\t.globl {name}")
                    out += [f"{name}:", f"\t.space {m.group(3)}"]
                    out.append("\t.text")
                continue
            m = RE_DATA_SECTION.match(line)
            if m:
                data_sect, skipping = DATA_SECTIONS[m.group(1) or m.group(2)], True
                continue
            if data_sect is not None:
                if RE_TEXT_SECTION.match(line):
                    data_sect, skipping = None, False
                    out.append(line)
                    continue
                if RE_ALIGN.match(line):
                    skipping = True       # objects are placed by address
                    continue
                m = RE_DATA_LABEL.match(line)
                if m:
                    name = m.group(1)
                    if name not in place:
                        unplaced(name)
                    skipping = place[name] is None
                    if not skipping:
                        sec, flags = place[name]
                        out += [f"\t.section {sec}, {flags}", line]
                    continue
                if RE_GLOBL.match(line) or not skipping:
                    out.append(line)
                continue
        m = re.match(r"^\s*\.end\s+(\S+)", line)
        if m:
            in_func = False
        # maspsx rewrites cc1's `.rdata` as `.section .rodata` (mini3
        # 801015A4); both open the table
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
            cur_fn, in_func = m.group(1), True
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


def _bns_link_map(key):
    """A BNS overlay's rows of tools/psyq_link.bns.json (one file for the whole
    container, keyed by container offset), re-keyed by load address like an
    image's own psyq_link file; None when the image is not a BNS overlay."""
    return _psyq_json(key, "link") if key.startswith("bns.") else None


def _psyq_link_map():
    """The relink map gen-link uses for the selected image: its psyq_link file,
    or for a BNS overlay its rows of psyq_link.bns.json; None when there is none."""
    if PSYQ_LINK.exists():
        return json.loads(PSYQ_LINK.read_text())
    return _bns_link_map(IMAGE_KEY)


def _psyq_carveouts(funcs, c_extents, libdir, gp0):
    """Every relink-proven module in tools/psyq_link.json becomes a carve at
    its exact address extent [base, base+size). The build drops these ranges
    from 800_split.s by ADDRESS (see cmd_gen_link), so the disassembler's
    glabel/dlabel boundaries are irrelevant — a module may cover a partial
    span or straddle a data-as-code label. A module overlapping a C-matched
    function is skipped (C wins). Returns [(start, end, key, words, labels)]
    with labels = [(offset, symbol, is_global)] for every disassembled
    function start and SDK symbol inside the extent."""
    link_map = dict(_psyq_link_map() or {})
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


def _emit_exe_header(gen_dir):
    """Write the selected image's 0x800-byte PS-EXE header as asm, copied verbatim from the original bytes.

    Sony's linker wrote these headers, not the developers, and nothing in the build needs to vary their fields,
    so they come from the user's own disc like the data does (the main EXE's used to be a hand-written
    asm/header.s). Copying words is both simpler and impossible to get subtly wrong (a mistyped .text size
    would only show up as a link-time ASSERT much later)."""
    img = image_by_key(IMAGE_KEY)
    head = (ROOT / "orig" / img["file"]).read_bytes()[:FILE_BASE]
    # a carved BNS overlay is header-less (FILE_BASE 0): the file starts at the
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


# A reference by the old address name (func_80114F98) to a function that now has a real name
# (Boxing_DrawFrame_80114F98) still links: gen-undefined defines every func_ADDR symbol from its
# address, so the build cannot catch it. Addresses are unique only per image (the BNS overlays share
# load addresses, the minigames overlap), so a reference is stale only when the address is named in
# the image the file belongs to: its src/ directory, or for an include/ header every image whose
# sources include it. A BNS overlay also sees the main EXE's names (it calls into the resident EXE).
_FUNC_REF_RE = re.compile(r"\bfunc_([0-9A-Fa-f]{8})\b")
_INCLUDE_RE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)


def _image_func_names(key):
    """VRAM address -> real name of every named function the image defines (C or handwritten asm)
    or links from Sony's objects (its psyq_names file, synthetic labels left out)."""
    saved, out = IMAGE_KEY, {}
    globals()["IMAGE_KEY"] = key
    try:
        for p in src_files():
            for n in unit_functions(p):
                if not n.startswith("func_"):
                    out[addr_in_name(n)] = n
        img_dir = ROOT / image_by_key(key)["src"]
        for p in img_dir.rglob("*.s") if img_dir.is_dir() else ():
            if addr_in_name(p.stem) is not None and not p.stem.startswith("func_"):
                out[addr_in_name(p.stem)] = p.stem
    finally:
        globals()["IMAGE_KEY"] = saved
    names_file, _ = psyq_paths(key)
    if names_file.exists():
        for a, v in json.loads(names_file.read_text()).items():
            name = v.get("name") if isinstance(v, dict) else None
            if name and not _SDK_SYNTHETIC.match(name):
                out.setdefault(int(a, 16), name)
    return out


def stale_func_refs(keys):
    """(path, line, func_ADDR, real name) for every reference in src/ or include/ (code and comments)
    to a function by its address name although the file's image names it. Frozen legacy units
    (tools/legacy_asm.json) are left alone: their text is pinned by hash."""
    legacy = set(json.loads((ROOT / "tools" / "legacy_asm.json").read_text()))
    dirs = {k: ROOT / image_by_key(k)["src"] for k in dump_keys()}
    names = {k: _image_func_names(k) for k in keys}
    if any(k.startswith("bns.") for k in keys):
        main = names.get("main") or _image_func_names("main")
        for k in keys:
            if k.startswith("bns."):
                for a, n in main.items():
                    if a < 0x80100000:
                        names[k].setdefault(a, n)

    def image_of(path):
        return next((k for k, d in dirs.items() if d in path.parents), None)

    sources = sorted(p for p in (ROOT / "src").rglob("*") if p.suffix in (".c", ".h"))
    headers = {h.name: h for h in sorted((ROOT / "include").iterdir()) if h.is_file()}
    users = {h: set() for h in headers}
    for p in sources:
        for inc in _INCLUDE_RE.findall(p.read_text(errors="replace")):
            if Path(inc).name in users:
                users[Path(inc).name].add(image_of(p))
    grew = True
    while grew:                                  # a header included by a header has its users too
        grew = False
        for h, path in headers.items():
            for inc in _INCLUDE_RE.findall(path.read_text(errors="replace")):
                inc = Path(inc).name
                if inc in users and not users[h] <= users[inc]:
                    users[inc] |= users[h]
                    grew = True
    todo = [(p, {image_of(p)}) for p in sources] + [(headers[h], users[h]) for h in headers]
    out = []
    for path, imgs in todo:
        rel = str(path.relative_to(ROOT))
        imgs = [k for k in imgs if k in names]
        if rel in legacy or not imgs:
            continue
        for ln, line in enumerate(path.read_text(errors="replace").splitlines(), 1):
            for m in _FUNC_REF_RE.finditer(line):
                a = int(m.group(1), 16)
                real = sorted({names[k][a] for k in imgs if a in names[k]})
                if real:
                    out.append((rel, ln, m.group(0), "/".join(real)))
    return out


# Every declaration of a function must match its definition. Addresses and names are unique only per
# image, so a declaration is compared with the definition in the image of the file it is compiled
# into (a BNS overlay also with the main EXE's, which it calls into); a header's declaration is checked
# in every file that includes it. Types are compared as C sees them (typedefs resolved, so s32 and int
# are the same), from clang's AST of each file. A call with no prototype in scope is a missing
# declaration. An unprototyped K&R declaration `T f();` is allowed only with a comment on its line or
# the line above saying why. A file whose shipped code needs a different call type declares the function
# itself, once, below its includes, with a `//` comment block directly above that starts with DECLARED_AS
# and says how it differs; that file defines DECLARES_<name> before its includes, so the header's
# prototype (wrapped in #ifndef DECLARES_<name>) stays out of it. A file needing two call types for one
# function casts the function at its minority calls.
DECLARED_AS = "// Declared as "
_PROTO_ID = re.compile(r"(?<!struct )(?<!union )(?<!enum )\b[A-Za-z_]\w*")
_IMPLICIT_RE = re.compile(r"^(.*?):(\d+):\d+: (?:warning|error): (?:implicit declaration of function|"
                          r"call to undeclared function) '(\w+)'", re.M)


def _proto_canon(t, tdefs, depth=0):
    def sub(m):
        u = tdefs.get(m.group(0))
        if u is None or depth > 20 or "unnamed" in u or "anonymous" in u:
            return m.group(0)
        u = _proto_canon(u, tdefs, depth + 1)
        return f"({u})" if "(" in u else u
    return re.sub(r"\s+", " ", _PROTO_ID.sub(sub, t)).strip()


def _proto_decls(f):
    """(file, [(name, decl file, line, canonical type, written type, has body, storage/inline flag, implicit)])
    for every function declaration in one C file's translation unit, headers included."""
    r = subprocess.run(["clang", "-target", "mipsel-unknown-none-elf", "-std=gnu89", "-fsyntax-only",
                        "-Wno-everything", "-Wimplicit-function-declaration", "-ferror-limit=0", "-nostdinc",
                        "-I", str(ROOT / "include"), "-I", str(f.parent), "-Xclang", "-ast-dump=json", str(f)],
                       capture_output=True, text=True)
    try:
        ast = json.loads(r.stdout)
    except ValueError:
        return f, None
    # the JSON dump writes a location's file and line only when they change, in document order
    cur = {"file": str(f), "line": 0}
    tdefs, out = {}, []

    def note(loc):
        for k in ("spellingLoc", "expansionLoc"):
            if k in loc:
                note(loc[k])
        cur.update({k: loc[k] for k in ("file", "line") if k in loc})

    def walk(n):
        if isinstance(n, list):
            for x in n:
                walk(x)
            return
        if not isinstance(n, dict):
            return
        here = None
        if "loc" in n:
            note(n["loc"])
            here = (cur["file"], cur["line"])
        for k in ("begin", "end"):
            if k in n.get("range", {}):
                note(n["range"][k])
        kind = n.get("kind")
        ty = n.get("type", {}).get("qualType", "")
        if kind == "TypedefDecl" and "name" in n:
            tdefs[n["name"]] = ty
        elif kind == "FunctionDecl" and here:
            body = any(isinstance(x, dict) and x.get("kind") == "CompoundStmt" for x in n.get("inner", ()))
            local = n.get("storageClass") == "static" or bool(n.get("inline"))
            out.append((n["name"], here[0], here[1], _proto_canon(ty, tdefs), ty, body, local, False))
        for k, v in n.items():
            if k not in ("loc", "range", "type", "referencedDecl", "decl") and isinstance(v, (dict, list)):
                walk(v)
    walk(ast.get("inner", []))
    for m in _IMPLICIT_RE.finditer(r.stderr):
        out.append((m.group(3), str((f.parent / m.group(1)).resolve()), int(m.group(2)), "", "int ()",
                    False, False, True))
    return f, out


def prototype_mismatches(keys):
    """(path, line, message) for every declaration of a function, in the images `keys`, whose type differs
    from the function's definition in the same image, every call with no prototype in scope, and every
    uncommented K&R `()` declaration. Frozen legacy units (tools/legacy_asm.json) are left alone."""
    import concurrent.futures
    legacy = set(json.loads((ROOT / "tools" / "legacy_asm.json").read_text()))
    dirs = {k: ROOT / image_by_key(k)["src"] for k in dump_keys()}
    want = set(keys) | ({"main"} if any(k.startswith("bns.") for k in keys) else set())
    files = [p for k in want for p in sorted(dirs[k].rglob("*.c")) if dirs[k].is_dir()]
    image_of = {p: next(k for k in want if dirs[k] in p.parents) for p in files}
    with concurrent.futures.ProcessPoolExecutor() as ex:
        scans = dict(ex.map(_proto_decls, files, chunksize=8))
    failed = [p for p, s in scans.items() if s is None]
    if failed:
        sys.exit(f"check-c: clang could not parse {len(failed)} files, e.g. {failed[0].relative_to(ROOT)}")
    defs = {k: {} for k in want}
    for p, decls in scans.items():
        for name, df, line, canon, ty, body, local, _ in decls:
            if body and not local:
                defs[image_of[p]][name] = (canon, ty, Path(df).relative_to(ROOT), line)
    sdk = _sdk_prototypes()
    out, seen = [], set()
    text = {}
    for p, decls in scans.items():
        k = image_of[p]
        if k not in keys:
            continue
        for name, df, line, canon, ty, body, local, implicit in decls:
            d = defs[k].get(name) or (defs["main"].get(name) if k.startswith("bns.") else None) or sdk.get(name)
            if body or d is None or (df, line, name, k) in seen:
                continue
            seen.add((df, line, name, k))
            rel = str(Path(df).relative_to(ROOT))
            if rel in legacy or str(p.relative_to(ROOT)) in legacy:
                continue
            where = f"{d[2]}:{d[3]}"
            if implicit:
                out.append((rel, line, f"calls {name} with no prototype in scope (defined at {where})"))
            elif ty.endswith("()") and not ty.endswith("(void)"):
                lines = text.setdefault(df, Path(df).read_text(errors="replace").split("\n"))
                if not any("//" in lines[i] for i in (line - 2, line - 1) if 0 <= i < len(lines)):
                    out.append((rel, line, f"declares {name} without a prototype ({ty}) and no comment "
                                           f"saying why; defined as {d[1]} at {where}"))
            elif canon != d[0]:
                lines = text.setdefault(df, Path(df).read_text(errors="replace").split("\n"))
                if not _declared_as_comment(lines, line):
                    out.append((rel, line, f"declares {name} as {ty}; defined as {d[1]} at {where} (a declaration "
                                           f"that differs needs a `// Declared as ...` comment directly above it)"))
    return sorted(set(out))


def _sdk_prototypes():
    """name -> (canonical type, type, header, line) of every Sony library prototype in include/lib*.h: the reference
    a declaration of a Psy-Q function (which has no C definition) is compared with."""
    heads = sorted(p.name for p in (ROOT / "include").glob("lib*.h"))
    tmp = ROOT / "build" / "check_c_sdk.c"
    tmp.parent.mkdir(exist_ok=True)
    tmp.write_text('#include "ctx.h"\n' + "".join(f'#include "{h}"\n' for h in heads))
    try:
        _, decls = _proto_decls(tmp)
    finally:
        tmp.unlink()
    out = {}
    for name, df, line, canon, ty, body, local, implicit in decls or ():
        if not implicit and re.match(r"lib\w*\.h$", Path(df).name) and Path(df).parent == ROOT / "include":
            out.setdefault(name, (canon, ty, Path(df).relative_to(ROOT), line))
    return out


def _declared_as_comment(lines, line):
    """True when the `//` comment block directly above 1-based `line` starts with `// Declared as `."""
    i = line - 2
    if i < 0 or not lines[i].lstrip().startswith("//"):
        return False
    while i > 0 and lines[i - 1].lstrip().startswith("//"):
        i -= 1
    return lines[i].lstrip().startswith(DECLARED_AS)


def cmd_check_c(args):
    paths = sorted((ROOT / "src").rglob("*.c")) if args.all_images else src_files()
    counts = check_c_sources(paths)
    print(f"check-c: {counts['plain']} sources without explicit asm; "
          f"{counts['legacy']} frozen assembly-assisted sources (tools/legacy_asm.json)")
    stale = stale_func_refs(dump_keys() if args.all_images else [IMAGE_KEY])
    for rel, ln, old, real in stale:
        print(f"check-c: {rel}:{ln}: {old} is {real} in this image; use the name", file=sys.stderr)
    if stale:
        sys.exit(f"check-c: {len(stale)} references by an old func_ address name (see above)")
    print("check-c: no references by an old func_ address name to a named function")
    bad = prototype_mismatches(dump_keys() if args.all_images else [IMAGE_KEY])
    for rel, ln, msg in bad:
        print(f"check-c: {rel}:{ln}: {msg}", file=sys.stderr)
    if bad:
        sys.exit(f"check-c: {len(bad)} function declarations or calls that do not match the definition (see above)")
    print("check-c: every function declaration matches its definition or says how it differs (// Declared as)")
    # the data checks read the linked build: check-c --all-images needs every image built (build.sh all)
    cmd_check_data(args)


# ==============================================================================
# check-data: data definitions in C that the byte-identical build cannot catch
# ==============================================================================
#
# A data object defined in C is placed at the address its name carries and its bytes leave the dump, so a
# definition that is too long (swallowing the next object), too short (stopping mid-string), or reached through
# the wrong symbol still rebuilds every byte. check-data reads the linked build (map.json, ape.elf, every unit's
# relocations, the image's bytes) and clang's view of each definition, and fails on five shapes:
#   interior  an image word, a symbol or a relocation that points inside a C object at an offset that is not an
#             element boundary of its declared type (array elements, and the members of a struct at any depth),
#             or into the middle of a string / 0xFFFF text pool;
#   truncated an object whose last string or text runs on past its end (no NUL / 0xFFFF inside it, and the
#             bytes after it, up to the terminator, start no other object); one followed by non-zero bytes that
#             nothing else names or points into (the run up to the next label or pointer target: read through
#             this object, or by nobody); one the code reads past its end by a constant offset or index;
#             and, past labels only the disassembler made (D_/T_/jtbl_/func_/L + address, which no C file,
#             header, name-ledger entry or relocation names: they hid MINI1's sinTable behind its 30th entry), one
#             whose following bytes the evidence says it goes on into: a subscript mask or guard larger than
#             its length (`X[i & 0x3FF]`, `for (i = 0; i < n; ...)`, `if (i >= n) return`, `if (k >= 8) k = 7`),
#             a last string that runs on, or bytes that continue its elements (a monotonic run of numbers with
#             the same steps, one zero/pointer/other word shape shared by every element, rows of strings);
#             and a sentinel loop (`for (i = 0; X[i] != C; i++)`) that none of its elements stops;
#   one       a one-element array (`T x[1]`, `T x[] = { v }`) that some C file indexes with a variable;
#   named     a pointer-table entry `&X[k]` / `X + k` whose address starts another object, or that reaches
#             into another object through X, or code that reaches another object as X + offset: the entry
#             should name that object; also code that reaches before its start (`&X[-1]`, `X - 4`);
#   overread  a subscript guard, mask (not a byte extract) or pointer walk that takes it past its end where no
#             hidden run corroborates it: past the file image (.bss), into a named neighbour, or past the first
#             pointer target -- a possible over-read: fix the length, prove the bound (`// Ends here: `), or state
#             the original over-read (`// Reads past its end: `).
# Indexes are compared in bytes, in the element type the subscript reads (a cast or a file's own extern).
# The main EXE and the BNS overlays reach into each other by address: with --all-images an overlay's
# references into the main EXE count for its objects, and the main EXE's into an overlay's slot count as readers.
# A real exception is a `//` line in the comment block directly above the definition that starts with the
# check's phrase (DATA_EXCEPTIONS) and says why.
DATA_EXCEPTIONS = {
    "pool": "// String pool: ",          # pointers into the middle of this char array / text block are meant
    "interior": "// Pointed into: ",     # other pointers inside this object are honest (say whose)
    "truncated": "// Ends here: ",       # the bytes after it are not part of it (say what they are)
    "one": "// One element: ",           # one element although indexed with a variable (say why)
    "named": "// Named by offset: ",     # pointer entries reach other objects by offset on purpose (say why)
    "overread": "// Reads past its end: ",   # the shipped code really reads past it (an original bug: say where)
}
# an over-read is also allowed by a proof that the access stays inside (`// Ends here: `) or by a reason it
# reaches the neighbour on purpose (`// Named by offset: `)
_DATA_EXCEPTIONS_ALSO = {"overread": ("truncated", "named")}
_DATA_SRC_RE = re.compile(r"^src \((\S+) data \.(\w+)\.(\S+)\)$")
_SCALAR_SIZES = {1: ("char", "signed char", "unsigned char", "_Bool"),
                 2: ("short", "unsigned short", "short int", "unsigned short int"),
                 4: ("int", "unsigned int", "long", "unsigned long", "long int", "unsigned long int", "float",
                     "unsigned", "signed"),
                 8: ("long long", "unsigned long long", "double")}
_SCALAR_SIZE = {n: s for s, ns in _SCALAR_SIZES.items() for n in ns}


def _elf_read(path):
    """(sections [(name, type, offset, size, link, info)], symbols [(name, value, type, shndx)], bytes) of an
    ELF32 little-endian file: just enough to read a unit's relocations and the linked symbol table."""
    d = path.read_bytes()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    raw = [struct.unpack_from("<10I", d, shoff + i * shentsize) for i in range(shnum)]

    def cstr(sec, off):
        o = raw[sec][4] + off
        return d[o:d.index(b"\0", o)].decode(errors="replace")
    secs = [(cstr(shstrndx, s[0]), s[1], s[4], s[5], s[6], s[7]) for s in raw]
    syms = []
    for s in secs:
        if s[1] == 2:                                       # SHT_SYMTAB
            for j in range(s[3] // 16):
                nm, val, _size, info, _other, shndx = struct.unpack_from("<IIIBBH", d, s[2] + j * 16)
                syms.append((cstr(s[4], nm), val, info & 0xF, shndx))
    return secs, syms, d


def _unit_relocs(path, secbase, symval):
    """(section, offset, type, symbol name, target address, addend, instruction word) for every data or code
    relocation of one object file whose symbol resolves to a linked address. A section symbol resolves through
    `secbase` (the map's placement of that section), a named one through the linked ELF's `symval`."""
    secs, syms, d = _elf_read(path)
    out = []
    for sec in secs:
        if sec[1] != 9:                                     # SHT_REL
            continue
        tname, _t, toff, _ts, _l, _i = secs[sec[5]]
        if not tname.startswith((".text.", ".data.", ".sdata.", ".rodata.", ".bss.", ".sbss.")):
            continue
        hi = {}
        for j in range(sec[3] // 8):
            off, info = struct.unpack_from("<II", d, sec[2] + j * 8)
            typ, (sname, sval, stype, shndx) = info & 0xFF, syms[info >> 8]
            if typ not in (2, 5, 6, 7):                     # R_MIPS_32, HI16, LO16, GPREL16
                continue
            word = struct.unpack_from("<I", d, toff + off)[0]
            if stype == 3:                                  # STT_SECTION
                sname = secs[shndx][0]
                m = re.match(r"\.text\.chunk_([0-9A-F]{8})$", sname)
                base = int(m.group(1), 16) if m else secbase.get(sname)
            else:
                base = symval.get(sname)
            if base is None:
                continue
            base += sval if stype == 3 else 0
            if typ == 5:
                hi[sname] = word & 0xFFFF
                continue
            if typ == 2:
                add = word - (1 << 32) if word >= 0x80000000 and base >= 0x80000000 else word
            else:
                lo = word & 0xFFFF
                add = lo - ((lo & 0x8000) << 1)
                if typ == 6:
                    add += hi.get(sname, 0) << 16
            out.append((tname, off, typ, sname, (base + add) & 0xFFFFFFFF, add, word))
    return out


def _data_facts(f):
    """(file, (definitions, indexed, typedefs, consts, bounds, sentinels)) from clang's AST of one C file: every
    file-scope definition of an object in that file as (name, declared type, line), the names some expression in
    it indexes with a non-constant subscript or offset, the constant subscripts and offsets of each name (negative
    ones too) with the element type they read, the highest index guards, masks and pointer walks imply for each,
    and its sentinel loops."""
    r = subprocess.run(["clang", "-target", "mipsel-unknown-none-elf", "-std=gnu89", "-fsyntax-only", "-w",
                        "-ferror-limit=0", "-nostdinc", "-I", str(ROOT / "include"), "-I", str(f.parent),
                        "-Xclang", "-ast-dump=json", str(f)], capture_output=True, text=True)
    try:
        ast = json.loads(r.stdout)
    except ValueError:
        return f, None
    cur = {"file": str(f), "line": 0}
    defs, indexed, tdefs, anon, consts, nline = [], set(), {}, {}, {}, {}

    def note(loc):
        for k in ("spellingLoc", "expansionLoc"):
            if k in loc:
                note(loc[k])
        cur.update({k: loc[k] for k in ("file", "line", "col") if k in loc})

    def bare(n):
        while n.get("kind") in ("ImplicitCastExpr", "ParenExpr", "CStyleCastExpr") and n.get("inner"):
            n = n["inner"][0]
        return n

    def const(n):
        n = bare(n)
        k = n.get("kind")
        if k in ("IntegerLiteral", "CharacterLiteral", "UnaryExprOrTypeTraitExpr"):
            return True
        if k == "DeclRefExpr":
            return n.get("referencedDecl", {}).get("kind") == "EnumConstantDecl"
        if k in ("UnaryOperator", "BinaryOperator", "ConditionalOperator"):
            return all(const(x) for x in n.get("inner", ()))
        return False

    def array_name(n):
        n = bare(n)
        return n.get("referencedDecl", {}).get("name") if n.get("kind") == "DeclRefExpr" else None

    def signed_literal(n):
        """The value of an integer literal, or of `-` one, else None."""
        n = bare(n)
        if n.get("kind") == "UnaryOperator" and n.get("opcode") == "-" and n.get("inner"):
            v = signed_literal(n["inner"][0])
            return -v if v is not None else None
        return int(n.get("value", "0"), 0) if n.get("kind") == "IntegerLiteral" else None

    def pointee(t):
        """The element type a pointer type points at: `s16 *` -> s16, `s16 (*)[3]` -> s16[3]."""
        m = re.fullmatch(r"(.*?)\s*\(\*\)\s*(\[.*\])", t)
        if m:
            return m.group(1) + m.group(2)
        return re.sub(r"\s*\*\s*$", "", t)

    def walk(n, top):
        if isinstance(n, list):
            for x in n:
                walk(x, top)
            return
        if not isinstance(n, dict):
            return
        if "loc" in n:
            note(n["loc"])
        here = (cur["file"], cur["line"], cur.get("col"))
        for k in ("begin", "end"):
            if k in n.get("range", {}):
                note(n["range"][k])
        kind, inner = n.get("kind"), n.get("inner", ())
        if "id" in n:
            nline[n["id"]] = here[1]
        if kind == "VarDecl" and top and n.get("storageClass") != "extern" and here[0] == str(f):
            t = n.get("type", {})
            defs.append((n["name"], t.get("qualType", ""), here[1]))
        elif kind == "RecordDecl" and not n.get("name"):
            # clang's layout dump names an anonymous record by where it is written
            anon[n.get("id")] = f"{n.get('tagUsed', 'struct')} (unnamed at {here[0]}:{here[1]}:{here[2]})"
        elif kind == "TypedefDecl" and top:
            tdefs[n["name"]] = n.get("type", {}).get("qualType", "")
            rt = [n]
            while rt and not isinstance(rt[-1].get("decl"), dict):
                x = rt.pop()
                rt.extend(c for c in x.get("inner", ()) if isinstance(c, dict))
            if rt and rt[-1]["decl"].get("id") in anon:
                tdefs[n["name"]] = re.sub(r"^(?:struct|union) \S+", anon[rt[-1]["decl"]["id"]],
                                          tdefs[n["name"]].replace("struct " + n["name"], "struct _")
                                                          .replace("union " + n["name"], "union _"))
        elif kind == "ArraySubscriptExpr" and len(inner) == 2 and not const(inner[1]):
            indexed.add(array_name(inner[0]))
        elif kind == "ArraySubscriptExpr" and len(inner) == 2 and signed_literal(inner[1]) is not None:
            # a constant subscript, negative ones too (`X[-1]`), in the units of the element type it is read
            # as (a cast `((u32 *)X)[3]` or a per-file extern of another shape changes them)
            name = array_name(inner[0])
            if name:
                consts.setdefault(name, {}).setdefault(
                    (signed_literal(inner[1]), n.get("type", {}).get("qualType", ""), "sub"), here[1])
        elif kind == "BinaryOperator" and n.get("opcode") in ("+", "-") and len(inner) == 2:
            for a, b in ((0, 1), (1, 0)):
                if inner[a].get("castKind") == "ArrayToPointerDecay" and not const(inner[b]):
                    indexed.add(array_name(inner[a]))
                elif inner[a].get("castKind") == "ArrayToPointerDecay" and array_name(inner[a]) and \
                        signed_literal(inner[b]) is not None and (a == 0 or n["opcode"] == "+"):
                    # `X + k` / `X - k`: a pointer k elements from the start
                    k = signed_literal(inner[b]) * (-1 if n["opcode"] == "-" else 1)
                    consts.setdefault(array_name(inner[a]), {}).setdefault(
                        (k, pointee(inner[a].get("type", {}).get("qualType", "")), "ptr"), here[1])
        for k, v in n.items():
            if k not in ("loc", "range", "type", "referencedDecl", "decl") and isinstance(v, (dict, list)):
                walk(v, top and kind == "TranslationUnitDecl")
    walk(ast, True)

    # the highest index the code implies for each array, `bounds`: {name: {(kind, use type): (top, why, line)}}.
    # A mask on the subscript (`X[i & 0x3FF]` -> 0x3FF; a byte extract `& 0xFF` / `& 0xFFFF` is kind "bytemask",
    # not a bound), a `%` (`X[k % 12]` -> 11), or the constants that the comparisons guarding the subscript
    # compare its variable with, each read the way it holds on that path: a loop's condition
    # (`for (i = 0; i < 6; i++) X[i]` -> 5, and `i != 6` in a counting-up loop), an if's then (`if (i < 0x18)`)
    # and else (`if (i >= 0x18) ...; else X[i]`), the left side of `&&` / `||` (`if (i >= 0x18 || X[i] < 0)`), an
    # earlier `if (...) return / break / continue / goto` or clamp (`if (k >= 8) k = 7;`) in the same block, a
    # count-down for's start (`for (i = 7; i >= 0; i--)`); `!` flips a guard; only an upper bound limits (a
    # lower-bound test `i < 0 || i >= 12` leaves 11); an assignment to the variable ends what its guards said.
    # Constants, enum values, + - * << >> % and ?: of bounded parts. A pointer local that walks an array in a loop
    # of known trip count (`p = X + k; for (i = 0; i < n; i++) { p[j]; p += c; }`) takes it up to
    # k + (n - 1) * c + max j. `sentinels`: loops that scan an array for an element that ends them
    # (`for (i = 0; X[i] != -1; i++)`). data_problems compares them with the declared length in bytes
    def kids(x):
        return [v for k, v in x.items() if k not in ("loc", "range", "type", "referencedDecl", "decl")
                and isinstance(v, (dict, list))]

    def nodes(n):
        stack = [n]
        while stack:
            x = stack.pop()
            if isinstance(x, list):
                stack.extend(x)
            elif isinstance(x, dict):
                yield x
                stack.extend(kids(x))

    def var_of(n):
        n = bare(n)
        d = n.get("referencedDecl", {}) if n.get("kind") == "DeclRefExpr" else {}
        return d.get("id") if d.get("kind") in ("VarDecl", "ParmVarDecl") else None

    enumval = {}
    for x in nodes(ast):
        if x.get("kind") == "EnumDecl":
            v = -1
            for c in x.get("inner", ()):
                if c.get("kind") != "EnumConstantDecl":
                    continue
                ce = [y for y in c.get("inner", ()) if y.get("kind") == "ConstantExpr" and "value" in y]
                try:
                    v = int(ce[0]["value"], 0) if ce else (v + 1 if v is not None else None)
                except ValueError:
                    v = None
                enumval[c.get("id")] = v

    def literal(n):
        n = bare(n)
        if n.get("kind") == "ConstantExpr" and n.get("inner"):
            n = bare(n["inner"][0])
        if n.get("kind") == "IntegerLiteral":
            return int(n.get("value", "0"), 0)
        if n.get("kind") == "UnaryOperator" and n.get("opcode") == "-" and n.get("inner"):
            v = literal(n["inner"][0])
            return -v if v is not None else None
        if n.get("kind") == "DeclRefExpr" and n.get("referencedDecl", {}).get("kind") == "EnumConstantDecl":
            return enumval.get(n["referencedDecl"].get("id"))
        return None

    flip = {"<": ">", "<=": ">=", ">": "<", ">=": "<=", "!=": "!=", "==": "=="}
    negate = {"<": ">=", "<=": ">", ">": "<=", ">=": "<", "!=": "==", "==": "!="}
    leaves = ("ReturnStmt", "GotoStmt", "BreakStmt", "ContinueStmt")
    bytemasks = (0xFF, 0xFFFF, 0xFFFFFFFF)

    # a guard is (condition, holds, counting) -- holds: the condition is true on the path (then, loop body,
    # `&&`'s right side) or false (else, after an early leave or clamp, `||`'s right side); counting: the
    # condition of a for loop that counts up, where `i != C` stops at C - 1 -- or ("limit", variable, top)
    def facts(e, holds, counting, out):
        e = bare(e)
        k, op, inner = e.get("kind"), e.get("opcode"), e.get("inner", ())
        if k == "UnaryOperator" and op == "!" and inner:
            return facts(inner[0], not holds, counting, out)
        if k == "BinaryOperator" and op in ("&&", "||") and len(inner) == 2:
            if (op == "&&") == holds:                   # a && b holds, or a || b fails: both parts do
                facts(inner[0], holds, False, out)
                facts(inner[1], holds, False, out)
            return
        if k == "BinaryOperator" and op in flip and len(inner) == 2:
            for a, b, o in ((0, 1, op), (1, 0, flip[op])):
                v, c = var_of(inner[a]), literal(inner[b])
                if v and c is not None:
                    o = o if holds else negate[o]
                    t = {"<": c - 1, "<=": c, "==": c}.get(o)
                    if o == "!=" and counting:
                        t = c - 1
                    if t is not None:
                        out[v] = min(out.get(v, t), t)

    def limits(guards):
        out = {}
        for g in guards:
            if g[0] == "limit":
                out[g[1]] = min(out.get(g[1], g[2]), g[2])
            else:
                facts(g[0], g[1], g[2], out)
        return out

    def top_of(x, limit):
        """The highest value subscript x can take under `limit`, or None."""
        x = bare(x)
        if literal(x) is not None:
            return literal(x)
        if var_of(x):
            return limit.get(var_of(x))
        ops = x.get("inner", ())
        if x.get("kind") == "ConditionalOperator" and len(ops) == 3:
            l1, l2 = dict(limit), dict(limit)
            facts(ops[0], True, False, l1)
            facts(ops[0], False, False, l2)
            a, b = top_of(ops[1], l1), top_of(ops[2], l2)
            return None if a is None or b is None else max(a, b)
        if x.get("kind") != "BinaryOperator" or len(ops) != 2:
            return None
        op = x.get("opcode")
        if op == "&":
            m = [literal(y) for y in ops if literal(y) is not None]
            return m[0] if m and m[0] >= 0 else None
        if op == "%":
            m = literal(ops[1])
            return m - 1 if m is not None and m > 0 else None
        a, b = top_of(ops[0], limit), top_of(ops[1], limit)
        if op == "-" and a is not None and literal(ops[1]) is not None:
            return a - literal(ops[1]) if a - literal(ops[1]) >= 0 else None
        if a is None or b is None or a < 0 or b < 0:
            return None
        return {"+": a + b, "*": a * b, "<<": a << b if b < 32 else None, ">>": a >> b}.get(op)

    def leaves_block(st):
        st = st or {}
        if st.get("kind") == "CompoundStmt" and st.get("inner"):
            st = st["inner"][-1]
        return st.get("kind") in leaves

    def clamps(cond, st):
        # `if (v >= 8) v = 7;`: when the condition fails v is under its bound, when it holds v is set to a
        # constant no larger than that
        st = st or {}
        if st.get("kind") == "CompoundStmt" and len(st.get("inner", ())) == 1:
            st = st["inner"][0]
        ops = st.get("inner", ())
        if st.get("kind") != "BinaryOperator" or st.get("opcode") != "=" or len(ops) != 2 or not var_of(ops[0]):
            return False
        lim = {}
        facts(cond, False, False, lim)
        lim = lim.get(var_of(ops[0]))
        return lim is not None and literal(ops[1]) is not None and 0 <= literal(ops[1]) <= lim

    def for_parts(n):
        """(variable, start, step, condition) of a for loop whose init sets one variable to a constant and whose
        increment steps it by a constant, else None."""
        inner = n.get("inner", [])
        if n.get("kind") != "ForStmt" or len(inner) != 5:
            return None
        init, cond, inc = inner[0] or {}, inner[2] or {}, inner[3] or {}

        def parts(e):                                   # the operands of a comma list
            e = bare(e)
            if e.get("kind") == "BinaryOperator" and e.get("opcode") == "," and len(e.get("inner", ())) == 2:
                return parts(e["inner"][0]) + parts(e["inner"][1])
            return [e]
        v = step = None
        for x in parts(inc):
            xo = x.get("inner", ())
            if x.get("kind") == "UnaryOperator" and x.get("opcode") in ("++", "--") and xo and var_of(xo[0]):
                v, step = var_of(xo[0]), 1 if x["opcode"] == "++" else -1
            elif x.get("kind") == "CompoundAssignOperator" and x.get("opcode") in ("+=", "-=") and len(xo) == 2 \
                    and var_of(xo[0]) and literal(xo[1]):
                v, step = var_of(xo[0]), literal(xo[1]) * (1 if x["opcode"] == "+=" else -1)
            if v and cond and v in {var_of(y) for y in nodes(cond) if y.get("kind") == "DeclRefExpr"}:
                break
            v = step = None
        a = None
        for x in parts(init) if init.get("kind") != "DeclStmt" else init.get("inner", ()):
            if x.get("kind") == "BinaryOperator" and x.get("opcode") == "=" and len(x.get("inner", ())) == 2 \
                    and var_of(x["inner"][0]) == v:
                a = literal(x["inner"][1])
            elif x.get("kind") == "VarDecl" and x.get("id") == v and x.get("inner"):
                a = literal(x["inner"][0])
        if v is None or a is None or not step:
            return None
        return v, a, step, cond

    def trips(n):
        """How many times a for loop of for_parts' shape runs its body, when its condition compares the
        variable with a constant; else None."""
        p = for_parts(n)
        if p is None:
            return None
        v, a, step, cond = p
        c = bare(cond)
        if c.get("kind") != "BinaryOperator" or len(c.get("inner", ())) != 2 or c.get("opcode") not in flip:
            return None
        for x, y, op in ((0, 1, c["opcode"]), (1, 0, flip[c["opcode"]])):
            if var_of(c["inner"][x]) == v and literal(c["inner"][y]) is not None:
                b = literal(c["inner"][y])
                if step > 0 and op in ("<", "<=", "!="):
                    span = b - a + (1 if op == "<=" else 0)
                elif step < 0 and op in (">", ">=", "!="):
                    span = a - b + (1 if op == ">=" else 0)
                else:
                    return None
                s = abs(step)
                if op == "!=" and span % s:
                    return None
                return max(0, -(-span // s))
        return None

    bounds, sentinels = {}, {}

    def bound(name, top, kind, why, use, line):
        key = (kind, use)
        if top > bounds.setdefault(name, {}).get(key, (-1,))[0]:
            bounds[name][key] = (top, why, line)

    def scan(n, guards):
        if isinstance(n, list):
            for x in n:
                scan(x, guards)
            return
        if not isinstance(n, dict):
            return
        kind, inner = n.get("kind"), n.get("inner", [])
        if kind == "ArraySubscriptExpr" and len(inner) == 2 and array_name(inner[0]) and not const(inner[1]):
            lim = limits(guards)
            top = top_of(inner[1], lim)
            if top is not None:
                masked = bare(inner[1]).get("opcode") == "&"
                kind2 = "bytemask" if masked and top in bytemasks else "evidence"
                why = "a subscript masked with & " + hex(top) if masked else f"a subscript its guards take up to [{top:#x}]"
                bound(array_name(inner[0]), top, kind2, why, n.get("type", {}).get("qualType", ""),
                      nline.get(n.get("id"), 0))
        if kind == "ForStmt" and len(inner) == 5:
            scan(inner[:4], guards)
            g = list(guards)
            p = for_parts(n)
            if inner[2]:
                g.append((inner[2], True, bool(p and p[2] > 0)))
            if p and p[2] < 0:
                g.append(("limit", p[0], p[1]))
            elif p and p[2] > 1 and trips(n):
                g.append(("limit", p[0], p[1] + (trips(n) - 1) * p[2]))    # `i += 8` stops at the last step
            sentinel(n, p)
            scan(inner[4], g)
        elif kind in ("ForStmt", "WhileStmt") and inner:
            scan(inner[:-1], guards)
            scan(inner[-1], guards + [(inner[0], True, False)] if kind == "WhileStmt" else guards)
        elif kind == "DoStmt" and len(inner) == 2:
            scan(inner, guards)                         # the body runs once before its condition is tested
        elif kind == "IfStmt" and inner:
            scan(inner[0], guards)
            scan(inner[1:2], guards + [(inner[0], True, False)])
            scan(inner[2:], guards + [(inner[0], False, False)])
        elif kind == "BinaryOperator" and n.get("opcode") in ("||", "&&") and len(inner) == 2:
            scan(inner[0], guards)
            scan(inner[1], guards + [(inner[0], n.get("opcode") == "&&", False)])
        elif kind == "ConditionalOperator" and len(inner) == 3:
            scan(inner[0], guards)
            scan(inner[1], guards + [(inner[0], True, False)])
            scan(inner[2], guards + [(inner[0], False, False)])
        elif kind == "CompoundStmt":
            g = list(guards)
            for st in inner:
                # a statement that sets or raises a guarded variable ends what its guards said about it
                ops = st.get("inner", ())
                v = None
                if st.get("kind") in ("BinaryOperator", "CompoundAssignOperator") and ops and \
                        (st.get("opcode") == "=" or st.get("kind") == "CompoundAssignOperator"):
                    v = var_of(ops[0])
                elif st.get("kind") == "UnaryOperator" and st.get("opcode") == "++" and ops:
                    v = var_of(ops[0])
                if v:
                    g = [x for x in g if (x[1] != v if x[0] == "limit" else v not in limits([x]))]
                scan(st, g)
                if st.get("kind") == "IfStmt" and len(st.get("inner", ())) == 2 and \
                        (leaves_block(st["inner"][1]) or clamps(*st["inner"])):
                    g.append((st["inner"][0], False, False))
        else:
            for k in kids(n):
                scan(k, guards)

    def sentinel(n, p):
        # `for (i = 0; X[i] != C; i++)` with no other way out of the body: some element must end it
        if not p or p[1] != 0 or p[2] != 1 or not p[3]:
            return
        if any(x.get("kind") in leaves for x in nodes(n["inner"][4])):
            return
        c = bare(p[3])
        sub, op, k = None, "!=", 0
        if c.get("kind") == "ArraySubscriptExpr":
            sub = c
        elif c.get("kind") == "BinaryOperator" and c.get("opcode") in flip and len(c.get("inner", ())) == 2:
            for x, y, o in ((0, 1, c["opcode"]), (1, 0, flip[c["opcode"]])):
                if bare(c["inner"][x]).get("kind") == "ArraySubscriptExpr" and literal(c["inner"][y]) is not None:
                    sub, op, k = bare(c["inner"][x]), o, literal(c["inner"][y])
        if sub is None or len(sub.get("inner", ())) != 2 or not array_name(sub["inner"][0]) or \
                var_of(sub["inner"][1]) != p[0]:
            return
        sentinels.setdefault(array_name(sub["inner"][0]), {}).setdefault(
            (op, k, sub.get("type", {}).get("qualType", "")), nline.get(sub.get("id"), 0))

    def plain(e):
        while e.get("kind") in ("ImplicitCastExpr", "ParenExpr") and e.get("inner"):
            e = e["inner"][0]
        return e

    def array_ref(e):
        """(array name, element type) when e names a file-scope array (no cast), else None."""
        e = plain(e)
        d = e.get("referencedDecl", {}) if e.get("kind") == "DeclRefExpr" else {}
        m = re.fullmatch(r"(.*?)\s*\[\d*\](.*)", d.get("type", {}).get("qualType", ""))
        return (d.get("name"), (m.group(1) + m.group(2)).strip()) if d.get("kind") == "VarDecl" and m else None

    def walk_base(e):
        """(array name, element type, start index) of `X`, `X + k`, `X - k` or `&X[k]`, else None."""
        e = plain(e or {})
        r = array_ref(e)
        if r:
            return r + (0,)
        ops = e.get("inner", ())
        if e.get("kind") == "BinaryOperator" and e.get("opcode") in ("+", "-") and len(ops) == 2:
            r, k = array_ref(ops[0]), signed_literal(ops[1])
            if r and k is not None and plain(ops[1]).get("kind") != "DeclRefExpr":
                return r + (k if e["opcode"] == "+" else -k,)
        if e.get("kind") == "UnaryOperator" and e.get("opcode") == "&" and ops:
            s = plain(ops[0])
            if s.get("kind") == "ArraySubscriptExpr" and len(s.get("inner", ())) == 2:
                r, k = array_ref(s["inner"][0]), signed_literal(s["inner"][1])
                if r and k is not None:
                    return r + (k,)
        return None

    def walks(fn):
        # pointer locals: their assignments, steps and constant-offset reads, with the loops around each
        sets, steps, reads, ptype, pname = {}, {}, {}, {}, {}

        def step_of(e):
            # `p++` / `++p` / `p += c` / `p = p + c` -> (variable, c)
            e = plain(e)
            ops = e.get("inner", ())
            if e.get("kind") == "UnaryOperator" and e.get("opcode") in ("++", "--") and ops and var_of(ops[0]):
                return var_of(ops[0]), 1 if e["opcode"] == "++" else -1
            if e.get("kind") == "CompoundAssignOperator" and e.get("opcode") in ("+=", "-=") and len(ops) == 2 \
                    and var_of(ops[0]) and literal(ops[1]) is not None:
                return var_of(ops[0]), literal(ops[1]) * (1 if e["opcode"] == "+=" else -1)
            if e.get("kind") == "BinaryOperator" and e.get("opcode") == "=" and len(ops) == 2 and var_of(ops[0]):
                r = plain(ops[1])
                ro = r.get("inner", ())
                if r.get("kind") == "BinaryOperator" and r.get("opcode") in ("+", "-") and len(ro) == 2 and \
                        var_of(ro[0]) == var_of(ops[0]) and literal(ro[1]) is not None:
                    return var_of(ops[0]), literal(ro[1]) * (1 if r["opcode"] == "+" else -1)
            return None

        def read(v, k):
            if v in ptype:
                reads[v] = None if k is None or reads.get(v, 0) is None else max(reads.get(v, 0), k)

        def rec(n, loops):
            if isinstance(n, list):
                for x in n:
                    rec(x, loops)
                return
            if not isinstance(n, dict):
                return
            kind, inner = n.get("kind"), n.get("inner", [])
            if kind == "VarDecl" and "*" in n.get("type", {}).get("qualType", "") and \
                    n.get("type", {}).get("qualType", "").count("*") == 1 and "(" not in n["type"]["qualType"]:
                ptype[n["id"]], pname[n["id"]] = pointee(n["type"]["qualType"]).strip(), n.get("name")
                if inner:
                    sets.setdefault(n["id"], []).append((walk_base(inner[0]), loops))
            st = step_of(n)
            if st and st[0] in ptype:
                steps.setdefault(st[0], []).append((st[1], loops, nline.get(n.get("id"), 0)))
                if kind == "UnaryOperator":
                    return
            elif kind == "BinaryOperator" and n.get("opcode") == "=" and len(inner) == 2 and var_of(inner[0]) \
                    and var_of(inner[0]) in ptype:
                sets.setdefault(var_of(inner[0]), []).append((walk_base(inner[1]), loops))
                rec(inner[1], loops)
                return
            elif kind == "ArraySubscriptExpr" and len(inner) == 2 and var_of(inner[0]):
                read(var_of(inner[0]), signed_literal(inner[1]))
            elif kind == "UnaryOperator" and n.get("opcode") == "*" and inner:
                e = plain(inner[0])
                eo = e.get("inner", ())
                if var_of(e):
                    read(var_of(e), 0)
                elif e.get("kind") == "UnaryOperator" and e.get("opcode") in ("++", "--") and eo and var_of(eo[0]):
                    read(var_of(eo[0]), 0 if e.get("isPostfix", True) else 1)
                elif e.get("kind") == "BinaryOperator" and e.get("opcode") == "+" and len(eo) == 2 and \
                        var_of(eo[0]):
                    read(var_of(eo[0]), signed_literal(eo[1]))
            elif kind == "MemberExpr" and n.get("isArrow") and inner and var_of(inner[0]):
                read(var_of(inner[0]), 0)
            if kind == "ForStmt" and len(inner) == 5:
                rec(inner[0], loops)
                rec(inner[1:], loops + (n.get("id"),))
                loopnode[n.get("id")] = n
            elif kind in ("WhileStmt", "DoStmt"):
                rec(inner, loops + (None,))
            else:
                for k in kids(n):
                    rec(k, loops)
        loopnode = {}
        rec(fn.get("inner", []), ())
        for v, ss in sets.items():
            if len(ss) != 1 or ss[0][0] is None or len(steps.get(v, ())) != 1 or reads.get(v) is None:
                continue
            (name, etype, k0), aloops = ss[0]
            c, sloops, line = steps[v][0]
            if c <= 0 or etype != ptype[v] or sloops[:len(aloops)] != aloops or reads[v] is None:
                continue
            n = 1
            for lp in sloops[len(aloops):]:
                t = trips(loopnode[lp]) if lp is not None else None
                if t is None:
                    n = None
                    break
                n *= t
            if not n or len(sloops) == len(aloops):
                continue
            top = k0 + (n - 1) * c + reads[v]
            bound(name, top, "evidence", f"a pointer walk ({pname[v]} += {c}, {n} times, from [{k0:#x}]) "
                                         f"that takes it up to [{top:#x}]", ptype[v], line)

    for fn in ast.get("inner", ()):
        if fn.get("kind") == "FunctionDecl":
            scan(fn.get("inner", []), [])
            walks(fn)
    return f, (defs, sorted(x for x in indexed if x), tdefs, consts, bounds, sentinels)


def _record_layouts(f):
    """{record name as clang spells it: (size, [(offset, depth, type, member name)])} for one C file."""
    r = subprocess.run(["clang", "-target", "mipsel-unknown-none-elf", "-std=gnu89", "-fsyntax-only", "-w",
                        "-ferror-limit=0", "-nostdinc", "-I", str(ROOT / "include"), "-I", str(f.parent),
                        "-Xclang", "-fdump-record-layouts-complete", str(f)], capture_output=True, text=True)
    out, cur = {}, None
    for line in r.stdout.splitlines():
        m = re.match(r"\s*([\d:\-]+) \|( +)(.*)$", line)
        if m:
            off, depth, what = int(m.group(1).split(":")[0]), (len(m.group(2)) - 1) // 2, m.group(3)
            if depth == 0:
                cur = out.setdefault(what, [0, []])
            elif cur is not None:
                ty, _, name = what.rpartition(" ")
                cur[1].append((off, depth, ty, name))
            continue
        m = re.match(r"\s*\| \[sizeof=(\d+)", line)
        if m and cur is not None:
            cur[0] = int(m.group(1))
            cur = None
    return out


def _type_dims(t):
    """(base type, [dimensions]) of a C type string as clang spells it: `struct Txt[5]` -> ('struct Txt', [5])."""
    t = re.sub(r"\((?!unnamed at )(?:[^()]|\([^()]*\))*\)", "()", t)   # a parameter list is no dimension
    base = re.sub(r"\[.*", "", t).strip()
    return base, [int(x) for x in re.findall(r"\[(\d+)\]", t[len(base):])]


def _resolve_type(t, tdefs):
    """(base type, [dimensions]) of a type with its typedefs resolved (`VEC3 x[4]`, VEC3 = s16[3] -> s16, [4, 3]);
    an anonymous record is spelled as clang's layout dump spells it."""
    base, dims = _type_dims(t)
    for _ in range(20):
        base = re.sub(r"\b(const|volatile)\s+", "", base).strip()
        if base not in tdefs:
            break
        b2, d2 = _type_dims(tdefs[base])
        base, dims = b2, dims + d2
    return re.sub(r"\((?:unnamed|anonymous) (?:struct |union )?at ", "(unnamed at ", base), dims


def _scalar_size(t):
    t = re.sub(r"\b(const|volatile|signed(?= \w))\b", "", t).strip()
    t = re.sub(r"\s+", " ", t)
    if "*" in t or t.startswith("enum "):
        return 4
    return _SCALAR_SIZE.get(t)


def _record_bounds(layouts, tdefs, name, size, depth=0):
    """Every offset inside one `size`-byte element of record `name` at which a member starts: members at any
    depth, array members element by element (and inside each element of an array of records); None when
    clang's dump has no such record."""
    rec = layouts.get(name)
    if rec is None or depth > 8:
        return None
    members = rec[1]
    out = {0}
    for i, (off, dp, ty, _n) in enumerate(members):
        out.add(off)
        base, ds = _resolve_type(ty, tdefs)
        if not ds:
            continue
        n = 1
        for x in ds:
            n *= x
        nxt = next((o for o, d2, _t, _ in members[i + 1:] if d2 <= dp), size)
        e = _scalar_size(base) or layouts.get(base, [0])[0] or ((nxt - off) // n if n else 0)
        inner = _record_bounds(layouts, tdefs, base, e, depth + 1) if base in layouts else None
        for k in range(n if e else 0):
            out.add(off + k * e)
            out.update(off + k * e + b for b in inner or ())
    return out


class _DataImage:
    """One built image as check-data sees it."""

    def __init__(self, key, out_dir):
        self.key = key
        mp, elf = out_dir / "gen" / "map.json", out_dir / "ape.elf"
        if not mp.exists() or not elf.exists():
            sys.exit(f"check-data: {key} has no build in {out_dir.relative_to(ROOT)} -- run build.sh {key} first")
        self.map = json.loads(mp.read_text())
        self.data, self.fbase, self.vram, self.size = _layout_geometry(key)
        self.objs, self.secbase, self.code, self.starts = [], {}, [], set()
        for k, v in self.map.items():
            src = v.get("source", "")
            if not k.startswith("chunk_"):             # a chunk is where the dump was cut, not a label
                self.starts.add(v["vram"])
            m = _DATA_SRC_RE.match(src)
            if m:
                self.objs.append((v["vram"], v["size"], m.group(3), m.group(1)))
                self.secbase[f".{m.group(2)}.{m.group(3)}"] = v["vram"]
            elif src.startswith("src ("):
                self.secbase[".text." + k] = v["vram"]
                if "switch table" not in src:
                    self.code.append((v["vram"], v["vram"] + v["size"]))
        self.objs.sort()
        self.code.sort()
        self.obj_at = {o[0]: o for o in self.objs}
        self._ostarts = [o[0] for o in self.objs]
        _secs, syms, _d = _elf_read(elf)
        self.symval, self.names_at = {}, {}
        for name, val, stype, shndx in syms:
            if not name or stype in (3, 4) or name.endswith(".NON_MATCHING") or name == "_gp":
                continue
            if name.startswith("func_") and name not in self.map:
                continue                     # the dump's or gen-undefined's name for a junk jal target, no label
            self.symval.setdefault(name, val)
            self.names_at.setdefault(val, set()).add(name)
        self.starts |= set(self.names_at)
        self._sorted_starts = sorted(self.starts)
        self.relocs = []
        for o in sorted((out_dir / "obj").glob("*.o")):
            if o.name not in ("header.o", "psyq_split.o"):
                self.relocs += [(o.name,) + r for r in _unit_relocs(o, self.secbase, self.symval)]

    def data_words(self):
        """[(address, value)] of every word of the image outside C function code."""
        if not hasattr(self, "_words"):
            cst, out = [c[0] for c in self.code], []
            for i in range(self.vram, self.vram + self.size - 3, 4):
                j = bisect.bisect_right(cst, i) - 1
                if not (j >= 0 and i < self.code[j][1]):
                    out.append((i, struct.unpack("<I", self.bytes_at(i, 4))[0]))
            self._words = out
        return self._words

    def inside(self, a):
        """The C object `a` lies strictly inside (not at its start), or None."""
        j = bisect.bisect_right(self._ostarts, a) - 1
        if j >= 0 and self.objs[j][0] < a < self.objs[j][0] + self.objs[j][1]:
            return self.objs[j]
        return None

    def bytes_at(self, a, n):
        i = self.fbase + a - self.vram
        return self.data[i:i + n] if self.vram <= a and i >= 0 else b""

    def next_start(self, a):
        """The first object, label or symbol start after address `a`, or the image end."""
        j = bisect.bisect_right(self._sorted_starts, a)
        nxt = self._sorted_starts[j] if j < len(self._sorted_starts) else self.vram + self.size
        return min(nxt, self.vram + self.size) if a < self.vram + self.size else nxt


def _texty(b):
    """True when bytes read as NUL-separated printable strings."""
    nz = [c for c in b if c]
    return len(nz) >= 2 and all(0x20 <= c < 0x7F or c in (9, 10, 13) or c >= 0x80 for c in nz) \
        and sum(0x20 <= c < 0x7F for c in nz) * 4 >= len(nz) * 3


def _u16s(b):
    return struct.unpack(f"<{len(b) // 2}H", b[:len(b) // 2 * 2])


def _is_text16(b):
    """True when bytes start like one of the game's 0xFFFF-terminated u16 texts (a 0xFF00-0xFF5F control word
    first, then a string the 0xFFFF ends)."""
    w = _u16s(b)
    return len(w) >= 2 and 0xFF00 <= w[0] <= 0xFF5F


_DUMP_LABEL_RE = re.compile(r"^(?:D_|T_|jtbl_|func_|\.L|L)[0-9A-F]{8}$")


def _names_in_sources(key):
    """Every dump-style address name (D_/T_/jtbl_/func_/L + 8 hex digits, any suffix cut) that the C files of
    image `key` (the main EXE: also src/*.c) or a header in include/ spell."""
    d = ROOT / image_by_key(key)["src"]
    files = list(d.rglob("*.c")) if d.is_dir() else []
    if key == "main":
        files += list((ROOT / "src").glob("*.c"))
    files += list((ROOT / "include").rglob("*.h"))
    out = set()
    for f in files:
        out.update(re.findall(r"\b((?:D_|T_|jtbl_|func_|L)[0-9A-F]{8})", f.read_text(errors="replace")))
    return out


def _ledger_rows():
    """The columns of every row of the local name ledger (VERIFIED_TSV; none in a release clone)."""
    if not VERIFIED_TSV.exists():
        return []
    return [line.split("\t") for line in VERIFIED_TSV.read_text().splitlines()
            if line.strip() and not line.startswith("#") and line.count("\t") >= 2]


def _hidden_tail_evidence(img, o, el, top, hidden):
    """Why C object `o` goes on into the bytes `hidden` after it that only the disassembler's own labels name,
    or None: (1) the code indexes it past its declared length (`top`: a mask on the subscript, or a constant the
    subscript variable is compared with) and those elements' bytes are not all zero; (2) the bytes continue its
    elements: a monotonic run of numbers goes on with steps of the same size, every element of a table of
    pointers or of records has one shape of zero / pointer / other words and the next one(s) have it too, or
    rows of strings go on with another string row. `top` is (bytes, why, file, line): how far the code reads."""
    if el is None:
        return None
    base, ds, e, _bounds = el
    n = o[1] // e if e else 0
    if ds and top is not None and top[0] > o[1]:
        row = o[1] // ds[0]
        if top[0] - o[1] <= len(hidden) and any(hidden[:top[0] - o[1]]):
            return (f"C code indexes it with {top[1]} ({top[2].relative_to(ROOT)}:{top[3]}): "
                    f"{-(-top[0] // row):#x} elements, {ds[0]:#x} declared")
    if not ds or n < 2 or not any(hidden):
        return None
    lo, hi = 0x80010000, 0x80200000

    def words(b):
        return struct.unpack(f"<{len(b) // 4}I", b[:len(b) // 4 * 4])

    def cls(w):
        return "z" if w == 0 else "p" if lo <= w < hi else "n"
    body = img.bytes_at(o[0], o[1])
    scalar = _scalar_size(base)
    pointer = "*" in base or "(" in base
    if scalar in (2, 4) and not pointer and base not in ("float", "double") and e == scalar and n >= 4:
        fmt = "<h" if e == 2 else "<i"
        if base.startswith("unsigned") or base in ("unsigned", "u16", "u32"):
            fmt = fmt.upper()
        vals = [struct.unpack_from(fmt, body, i)[0] for i in range(0, o[1] - e + 1, e)]
        nxt = [struct.unpack_from(fmt, hidden, i)[0] for i in range(0, min(len(hidden), 4 * e) - e + 1, e)]
        last = vals[-8:]
        d = [b - a for a, b in zip(last, last[1:])]
        if len(nxt) < 4 or not any(d):
            return None
        nd = [b - a for a, b in zip([last[-1]] + nxt, nxt)]
        up, down = all(x >= 0 for x in d), all(x <= 0 for x in d)
        big = max(abs(x) for x in d)
        if (up and all(0 <= x <= big + max(1, big // 2) for x in nd)) or \
                (down and all(-(big + max(1, big // 2)) <= x <= 0 for x in nd)):
            return (f"the numbers after it go on with its steps ({', '.join(map(str, last[-3:]))} | "
                    f"{', '.join(map(str, nxt))})")
        return None
    if e % 4 == 0 and (pointer or e >= 8) and len(hidden) >= e:
        sig = {tuple(cls(w) for w in words(body[i:i + e])) for i in range(0, o[1], e)}
        if len(sig) != 1:
            return None
        s = sig.pop()
        tail = [tuple(cls(w) for w in words(hidden[i:i + e])) for i in range(0, len(hidden) - e + 1, e)][:2]
        if not tail or tail[0] != s:
            return None
        if "p" in s or ("z" in s and "n" in s and len(tail) == 2 and tail[1] == s):
            return f"the {e:#x}-byte element after it has the shape of all {n} of its elements ({''.join(s)})"
        return None
    if e == 1 and len(ds) == 1 and body[-1] and hidden[0] and 0 in hidden and body.count(0) >= 2:
        # NUL-terminated strings back to back whose last one runs on (in any encoding: the bytes up to the
        # NUL lie in the range of its other non-zero bytes)
        nz = [c for c in body if c]
        run = hidden[:hidden.index(0)]
        if min(nz) <= min(run) and max(run) <= max(nz):
            return f"its last string runs on past its end ({len(run)} more bytes up to a NUL)"
    if e == 1 and len(ds) == 1:
        # one char array of strings at a fixed stride: a row each
        starts = [i for i in range(o[1]) if body[i] and (i == 0 or not body[i - 1])]
        if len(starts) >= 2 and starts[0] == 0 and o[1] % starts[1] == 0 and \
                starts == list(range(0, o[1], starts[1])):
            ds = [o[1] // starts[1], starts[1]]
    if e == 1 and len(ds) == 2 and len(hidden) >= ds[1]:
        r = ds[1]
        rows = [body[i:i + r] for i in range(0, o[1], r)] + [hidden[:r]]
        if all(x[0] and 0 in x and _texty(x) and not any(x[x.index(0):]) for x in rows):
            first = hidden[:r].split(bytes(1))[0]
            return f"the {r}-byte row after it is another string ({first!r})"
    return None


def data_problems(keys, all_images):
    """(path, line, message) for every data definition in the images `keys` that one of check-data's four
    checks rejects and no exception comment (DATA_EXCEPTIONS) allows."""
    import concurrent.futures
    dirs = {k: ROOT / image_by_key(k)["src"] for k in dump_keys()}
    files = {k: sorted(dirs[k].rglob("*.c")) if dirs[k].is_dir() else [] for k in keys}
    if "main" in keys:
        files["main"] += sorted((ROOT / "src").glob("*.c"))
    every = sorted({f for fs in files.values() for f in fs})
    with concurrent.futures.ProcessPoolExecutor() as ex:
        facts = dict(ex.map(_data_facts, every, chunksize=8))
    failed = [p for p, s in facts.items() if s is None]
    if failed:
        sys.exit(f"check-data: clang could not parse {len(failed)} files, e.g. {failed[0].relative_to(ROOT)}")
    texts, layouts, out = {}, {}, []

    def lines_of(p):
        return texts.setdefault(p, p.read_text(errors="replace").split("\n"))

    def excepted(d, check):
        if d is None:
            return False
        lines, i = lines_of(d["file"]), d["line"] - 2
        phrases = tuple(DATA_EXCEPTIONS[c] for c in (check,) + _DATA_EXCEPTIONS_ALSO.get(check, ()))
        while i >= 0 and lines[i].lstrip().startswith("//"):
            if lines[i].lstrip().startswith(phrases):
                return True
            i -= 1
        return False

    imgs = {k: _DataImage(k, ROOT / "build" / ("" if k == "main" else k) if all_images else BUILD) for k in keys}
    if any(k.startswith("bns.") for k in keys) and "main" not in imgs and (ROOT / "build" / "ape.elf").exists():
        imgs["main"] = _DataImage("main", ROOT / "build")      # read only for what it points at in the overlay
    for key in keys:
        img = imgs[key]
        # a BNS overlay reaches into the resident main EXE by address: its symbols and relocations there count
        foreign_syms, foreign_relocs, foreign_targets = {}, [], set()
        if key == "main":
            for k2, i2 in imgs.items():
                if k2.startswith("bns."):
                    for val, names in i2.names_at.items():
                        if val < i2.vram:
                            foreign_syms.setdefault(val, set()).update(f"{n} ({k2})" for n in names)
                    foreign_relocs += [(f"{k2} {r[0]}",) + r[1:] for r in i2.relocs if r[5] < i2.vram]
        elif key.startswith("bns.") and "main" in imgs:
            # and the main EXE names some overlay addresses itself (a slot several overlays share)
            # (only as readers of the bytes after an object: the slot is not this overlay's alone)
            m = imgs["main"]
            foreign_targets = {v for v, ns in m.names_at.items() if img.vram <= v < img.vram + img.size
                               and not all(n.startswith("func_") for n in ns)}     # (a jal target is no reader)
            foreign_targets |= {r[5] for r in m.relocs if img.vram <= r[5] < img.vram + img.size}
            # (D_800AF948_mechanismTables holds overlay addresses as plain words)
            foreign_targets |= {w for _a, w in m.data_words() if img.vram <= w < img.vram + img.size}
        defs, indexed, const_recs, top_recs, sent_recs = {}, set(), {}, {}, {}
        for f in files[key]:
            fd, idx, tdefs, consts, tops, sents = facts[f]
            for name, qt, line in fd:
                defs[name] = {"file": f, "line": line, "type": qt, "tdefs": tdefs}
            indexed |= set(idx)
            for n, ks in consts.items():
                const_recs.setdefault(n, []).extend((k, use, how, f, line) for (k, use, how), line in ks.items())
            for n, ts in tops.items():
                top_recs.setdefault(n, []).extend((t[0], kind, t[1], use, f, t[2]) for (kind, use), t in ts.items())
            for n, ss in sents.items():
                sent_recs.setdefault(n, []).extend((op, k, use, f, line) for (op, k, use), line in ss.items())

        def where(o):
            d = defs.get(o[2])
            return (str(d["file"].relative_to(ROOT)), d["line"]) if d else (f"{key}:{o[3]}", 0)

        def report(o, check, msg):
            if not excepted(defs.get(o[2]), check):
                rel, line = where(o)
                out.append((rel, line, f"{o[2]} ({key}): {msg} [{check}; allow with "
                                       f"`{DATA_EXCEPTIONS[check].strip()} <why>`]"))

        def element(o):
            """(base type, dims, element size, struct member offsets or None) of C object o."""
            d = defs.get(o[2])
            if d is None:
                return None
            base, ds = _resolve_type(d["type"], d["tdefs"])
            n = 1
            for x in ds:
                n *= x
            e = o[1] // n if n else o[1]
            bounds = None
            if base.startswith(("struct ", "union ")):
                if d["file"] not in layouts:
                    layouts[d["file"]] = _record_layouts(d["file"])
                bounds = _record_bounds(layouts[d["file"]], d["tdefs"], base, e)
            return base, ds, e, bounds

        def use_size(o, use, f):
            """The size of the element C file f reads object o's subscripts in (`use`: the subscript's type, as a
            cast or that file's own extern spells it), or o's declared row size when that is the same type."""
            el = element(o)
            if el is None or not el[1]:
                return None
            base, ds, _e, _b = el
            row = o[1] // ds[0]
            ub, uds = _resolve_type(use, facts[f][2]) if use else (base, ds[1:])
            if (ub, uds) == (base, ds[1:]):
                return row
            sz = _scalar_size(ub)
            if sz is None and ub.startswith(("struct ", "union ")):
                if f not in layouts:
                    layouts[f] = _record_layouts(f)
                sz = layouts[f].get(ub, [0])[0]
            if not sz:
                return row
            for x in uds:
                sz *= x
            return sz

        def reach(o, kinds):
            """(bytes, why, file, line): the furthest the evidence of `kinds` says C code indexes o, or None."""
            best = None
            for top, kind, why, use, f, line in top_recs.get(o[2], ()):
                u = use_size(o, use, f) if kind in kinds else None
                if u and (best is None or (top + 1) * u > best[0]):
                    best = ((top + 1) * u, why, f, line)
            return best

        def at(f, line):
            return f"{f.relative_to(ROOT)}:{line}" if line else str(f.relative_to(ROOT))

        def names_in(a, b):
            """The names of the objects and labels that start in [a, b), or that a lies inside."""
            out, o2 = [], img.inside(a)
            if o2:
                out.append(o2[2])
            j = bisect.bisect_left(img._sorted_starts, a)
            while j < len(img._sorted_starts) and img._sorted_starts[j] < b and len(out) < 4:
                x = img._sorted_starts[j]
                ns = img.names_at.get(x) or ({img.obj_at[x][2]} if x in img.obj_at else {f"{x:08X}"})
                out.append("/".join(sorted(ns)))
                j += 1
            return out

        def overread(o):
            """Guard, mask or walk evidence that C code indexes o past its end where no hidden run corroborates
            it: past the file image (.bss), into a named neighbour, or past the first pointer target."""
            ev = reach(o, ("evidence",))
            el = element(o)
            if ev is None or ev[0] <= o[1] or el is None:
                return False
            row = o[1] // el[1][0]
            n = -(-ev[0] // row)
            into = names_in(o[0] + o[1], o[0] + ev[0])
            where_ = ("past the file image (.bss)" if o[0] + o[1] >= img.vram + img.size else "")
            into = f"into {', '.join(into)}" if into else "into bytes nothing names"
            report(o, "overread", f"C code indexes it with {ev[1]} ({at(ev[2], ev[3])}): {n:#x} elements, "
                                  f"{el[1][0]:#x} declared; the {ev[0] - o[1]:#x} bytes after its {o[1]:#x} "
                                  f"{where_ + ', ' if where_ else ''}{into}: a possible over-read -- declare its "
                                  f"whole extent, prove the bound (`{DATA_EXCEPTIONS['truncated'].strip()} <why>`), "
                                  f"or state the original over-read")
            return True

        def check_interior(o, tgt, what):
            el = element(o)
            off = tgt - o[0]
            if el is None:
                return
            base, ds, e, bounds = el
            body = img.bytes_at(o[0], o[1])
            if e == 1 and ds:                                 # chars: a string, or a pool of strings
                row = ds[-1] if len(ds) > 1 else o[1]
                if off % row == 0:
                    return
                if _texty(body):
                    if not (excepted(defs.get(o[2]), "pool") and _scalar_size(base) == 1):
                        report(o, "pool", f"{what} points {off:#x} bytes into a string (a pool of strings must "
                                          f"be a char array with a `{DATA_EXCEPTIONS['pool'].strip()}` comment, "
                                          f"or be split into its strings)")
                    return
                return                                         # a byte table: any element is a boundary
            if e and off % e == 0:
                if e == 2 and not len(ds) > 1 and _is_text16(body) and 0xFFFF in _u16s(body[:off]):
                    if not excepted(defs.get(o[2]), "pool"):
                        report(o, "pool", f"{what} points {off:#x} bytes into a block of 0xFFFF texts "
                                          f"(split it into its texts)")
                return
            if bounds is not None and off % e in bounds:
                return
            report(o, "interior", f"{what} points {off:#x} bytes into it, not at an element or member of "
                                  f"`{defs[o[2]]['type']}`")

        # 1. interior: image words outside code, symbols, relocations
        for i, w in img.data_words():
            o = img.inside(w)
            if o:
                check_interior(o, w, f"the word at {i:08X}")
        for val, names in sorted(img.names_at.items()) + sorted(foreign_syms.items()):
            o = img.inside(val)
            if o:
                check_interior(o, val, "symbol " + "/".join(sorted(names)))
        by_name = {o[2]: o for o in img.objs}
        for unit, sec, off, typ, sname, tgt, add, word in img.relocs + foreign_relocs:
            src = img.obj_at.get((tgt - add) & 0xFFFFFFFF)
            o = img.inside(tgt)
            op = word >> 26
            access = typ in (6, 7) and (0x20 <= op <= 0x2E or op in (0x32, 0x3A))
            if src is None or add == 0:
                continue
            # a pointer-table entry is reported at the table (where its comment goes), a code reference at the
            # object whose name it goes through
            holder = by_name.get(sec.split(".", 2)[-1], src) if typ == 2 and not unit.startswith(("bns.", "main ")) \
                and sec.startswith((".data.", ".sdata.", ".rodata.")) else src
            if o is not None and o is not src:
                report(holder, "named", f"{sname}{add:+#x} in {unit} ({sec}) reaches {tgt - o[0]:#x} "
                                        f"bytes into {o[2]}: name that object")
            elif typ == 2 and sec.startswith((".data.", ".sdata.", ".rodata.")) and \
                    img.names_at.get(tgt, set()) - {sname}:
                others = "/".join(sorted(img.names_at[tgt] - {sname}))
                report(holder, "named", f"{sname}{add:+#x} in {unit} ({sec}) is {others}: name it")
            elif (add > src[1] or (add == src[1] and access)) and (img.names_at.get(tgt) or tgt in img.obj_at):
                other = "/".join(sorted(img.names_at.get(tgt) or {img.obj_at[tgt][2]}))
                report(src, "named", f"{unit} ({sec}) {'reads' if access else 'reaches'} {other} as "
                                     f"{sname}{add:+#x}, through this object's name")
            elif add > src[1] or (add == src[1] and access):
                report(src, "truncated", f"{unit} ({sec}) {'reads' if access else 'reaches'} "
                                         f"{sname}{add:+#x}, past its {src[1]:#x} bytes")
        # 2. truncated: a string or text that runs on past the object's end
        targets = {r[5] for r in img.relocs + foreign_relocs} | set(foreign_syms) | foreign_targets
        targets.update(w for _a, w in img.data_words())
        tsorted = sorted(targets)
        tsorted_set = set(tsorted)
        # a start that is more than the dump's guess: an object or function of the build (not a cut chunk), a
        # name some C file, header or name-ledger entry uses; a dump label (D_/T_/jtbl_/func_/.L + address) that nothing
        # else names is weak (pointer targets stop the run separately)
        named = _names_in_sources(key)
        ledger = {int(r[2], 16) for r in _ledger_rows() if r[0] == "global" and r[1] == key
                  and re.fullmatch(r"[0-9A-Fa-f]{8}", r[2])}

        def weak_name(n):
            return bool(_DUMP_LABEL_RE.match(n)) and n not in named

        strong = {v["vram"] for k, v in img.map.items() if not k.startswith("chunk_")}
        strong |= {a for a, ns in img.names_at.items() if not all(weak_name(n) for n in ns)}
        strong |= ledger
        strong = sorted(strong)

        def weak_in(a, b):
            return {n for x, ns in img.names_at.items() if a <= x < b for n in ns if weak_name(n)}

        def hidden_tail(o, end):
            """The run after `o` read past the dump's own labels (a disassembler's guess, which nothing else
            names) up to the next real start or pointer target, flagged only on evidence that `o` goes on."""
            j = bisect.bisect_right(strong, end)
            wstop = strong[j] if j < len(strong) else img.vram + img.size
            j = bisect.bisect_left(tsorted, end)
            wstop = min(wstop, tsorted[j]) if j < len(tsorted) else wstop
            hidden = img.bytes_at(end, wstop - end)
            if wstop <= end or o[2].startswith("L"):
                return False
            why = _hidden_tail_evidence(img, o, element(o), reach(o, ("evidence", "bytemask")), hidden)
            if why:
                labels = ", ".join(sorted(weak_in(end, wstop))[:3])
                labels = f"carry only the disassembler's labels ({labels})" if labels else "are named by nothing"
                report(o, "truncated", f"{why}; the {len(hidden):#x} bytes after its {o[1]:#x} (to {wstop:08X}) "
                                       f"{labels}: declare its whole extent, or say what they are")
                return True
            return False
        strong_set = set(strong)
        for o in img.objs:
            end = o[0] + o[1]
            if end >= img.vram + img.size or end in strong_set:
                overread(o)
                continue
            if end in img.starts:
                hidden_tail(o, end) or overread(o)
                continue
            nxt = img.next_start(end)
            body, after = img.bytes_at(o[0], o[1]), img.bytes_at(end, nxt - end)
            el = element(o)
            onebyte = (el is None and o[2].startswith("L")) or (el is not None and el[2] == 1 and el[1])
            if onebyte and body and body[-1] != 0 and after and after[0] != 0 and 0 in after \
                    and _texty(body[-8:] + after[:after.index(0)]):
                report(o, "truncated", f"its last string runs on past its {o[1]:#x} bytes "
                                       f"({body[-8:] + after[:after.index(0)]!r} ...)")
            elif len(body) >= 4 and _is_text16(body) and o[0] % 2 == 0:
                w = _u16s(body)
                tail = len(w)
                while tail and w[tail - 1] == 0:
                    tail -= 1
                if (not tail or w[tail - 1] != 0xFFFF) and 0xFFFF in _u16s(after) and tail == len(w):
                    report(o, "truncated", f"its 0xFFFF-terminated text runs on past its {o[1]:#x} bytes")
                    continue
            # the run after it up to the next label or the first address anything points at: bytes nothing
            # else names or points into are read through this object (its declared size stops short) or by nobody
            j = bisect.bisect_left(tsorted, end)
            stop = min(nxt, tsorted[j]) if j < len(tsorted) else nxt
            run = after[:stop - end]
            if any(run) and not o[2].startswith("L"):
                report(o, "truncated", f"the {len(run):#x} bytes after its {o[1]:#x} (to {stop:08X}, the next "
                                       f"label or pointer target) are not all zero and nothing else names or points "
                                       f"into them: declare its whole extent, or say what they are")
                continue
            hidden_tail(o, end) or overread(o)
        # 3. one element, indexed with a variable
        for o in img.objs:
            d = defs.get(o[2])
            dims = _resolve_type(d["type"], d["tdefs"])[1] if d else []
            if d and o[2] in indexed and dims[:1] == [1]:
                report(o, "one", f"`{d['type']}` has one element, but C code indexes it with a variable")
            # a constant subscript or offset past its end, or before its start (`X[-1]`, `X - 4`)
            for k, use, how, f, line in sorted(const_recs.get(o[2], ())) if d and dims else ():
                u = use_size(o, use, f)
                if not u:
                    continue
                lo = k * u
                expr = (f"{o[2]}[{'-' if k < 0 else ''}{abs(k):#x}]" if how == "sub"
                        else f"{o[2]} {'-' if k < 0 else '+'} {abs(k):#x}")
                if k < 0:
                    a = o[0] + lo
                    o2 = img.inside(a) or img.obj_at.get(a)
                    nm = "/".join(sorted(img.names_at.get(a, ()))) or (o2[2] + (f"+{a - o2[0]:#x}" if a > o2[0] else "")
                                                                       if o2 else "")
                    if nm:
                        report(o, "named", f"C code reaches {nm} as {expr} ({at(f, line)}), {-lo:#x} bytes "
                                           f"before its start, through this object's name: name that object")
                    else:
                        report(o, "truncated", f"C code reaches {-lo:#x} bytes before its start as {expr} "
                                               f"({at(f, line)})")
                elif lo + (u if how == "sub" else 0) > o[1]:
                    report(o, "truncated", f"C code {'indexes it with' if how == 'sub' else 'points at'} {expr} "
                                           f"({at(f, line)}), past its {o[1] // u:#x} elements of {u:#x} bytes")
            # a loop that scans it for an element that ends the loop, which none of its elements is
            body = img.bytes_at(o[0], o[1])
            for op, k, use, f, line in sent_recs.get(o[2], ()) if d and dims and len(body) == o[1] else ():
                u = use_size(o, use, f)
                if u not in (1, 2, 4) or o[1] % u:
                    continue
                ub = _resolve_type(use, facts[f][2])[0]
                fmt = {1: "b", 2: "h", 4: "i"}[u]
                if "*" in ub or ub.startswith("unsigned"):
                    fmt = fmt.upper()
                vals = struct.unpack(f"<{o[1] // u}{fmt}", body)
                test = {"!=": lambda v: v != k, "==": lambda v: v == k, "<": lambda v: v < k,
                        "<=": lambda v: v <= k, ">": lambda v: v > k, ">=": lambda v: v >= k}[op]
                if all(test(v) for v in vals):
                    report(o, "truncated", f"the loop at {at(f, line)} runs while `{o[2]}[i] {op} {k}`, from [0], "
                                           f"and none of its {len(vals)} elements stops it")
    return sorted(set(out))


def cmd_check_data(args):
    keys = dump_keys() if args.all_images else [IMAGE_KEY]
    bad = data_problems(keys, args.all_images)
    for rel, ln, msg in bad:
        print(f"check-data: {rel}:{ln}: {msg}", file=sys.stderr)
    if bad:
        sys.exit(f"check-data: {len(bad)} data definitions to fix (see above)")
    print(f"check-data: {len(keys)} image(s): no C data object is pointed into off its elements, runs a string "
          f"past its end, is a one-element array indexed with a variable, is reached through another's name, or is "
          f"indexed past its end with no reason given")



def split_unaligned_chunks(items):
    """A dump chunk that starts off a word boundary ends at the next one, and the rest of
    it is a chunk of its own (gen-link's emission loop opens the same section there)."""
    out = []
    for kind, start, end, payload in items:
        cut = (start + 3) & ~3
        if kind == "chunk" and start % 4 and cut < end:
            out += [(kind, start, cut, payload), (kind, cut, end, payload)]
        else:
            out.append((kind, start, end, payload))
    return out


def cmd_gen_link(args):
    check_c_sources(src_files())
    gen_dir = BUILD / "gen"
    gen_dir.mkdir(parents=True, exist_ok=True)
    _emit_exe_header(gen_dir)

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
        if not names and not scan_c_unit(p)[0]:     # a data-only unit has objects instead
            sys.exit(f"gen-link: no functions or data found in {p}")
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
    if _psyq_link_map():
        libdir = Path(os.environ.get(
            "PSYQ_LIBS", str(Path.home() / "ape-tools" / "psyq" / "v45" / "LIB"))).expanduser()
        if libdir.is_dir():
            link_map_gp0 = _psyq_link_map().get("__gp0__", 0)
            c_extents = [(vram_of(funcs[n]["start_off"]),
                          vram_of(funcs[n]["end_off"])) for n in span_group]
            psyq_items = _psyq_carveouts(funcs, c_extents, libdir, link_map_gp0)
        else:
            print(f"gen-link: {libdir} missing — lib region stays asm "
                  "(set PSYQ_LIBS to the Psy-Q 4.5 SDK's LIB directory)")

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

    # ---- data the C units define (place_unit_data): each object's bytes
    # come out of the dump by address, like a switch table's
    func_lines = {}
    for owner, group in span_group.items():
        f = funcs[owner]
        for j, n in enumerate(group):
            lo = addr_of(n)
            hi = addr_of(group[j + 1]) if j + 1 < len(group) else vram_of(f["end_off"])
            func_lines[n] = [lines[k] for k in range(f["start_line"], f["end_line"] + 1)
                             if lo <= line_vram[k] < hi and line_size(lines[k])]
    data_place, data_items = place_unit_data(units, func_lines)
    for s, e, *_ in data_items:
        if s < VRAM_BASE or (e > vram_of(FILE_BASE + total) and s < vram_of(FILE_BASE + total)):
            sys.exit(f"gen-link: C data at 0x{s:08X}-0x{e:08X} straddles the image's bounds")
    if data_items:
        psyq_cuts = sorted(psyq_cuts + [(s, e) for s, e, _b, _s, nobits in data_items
                                        if not nobits])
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

    def chunk_end(addr):
        """Where the asm chunk opened at `addr` stops: the next cut, or the image end."""
        k = bisect.bisect_right(cut_starts, addr)
        nxt = [s for s in cut_starts[k:k + 1]] + [s for s, _e in
                                                  [(vram_of(funcs[n]["start_off"]), 0) for n in span_group]
                                                  if s > addr]
        return min(nxt + [vram_of(FILE_BASE + total)])

    drop_by_start = {funcs[n]["start_line"]:
                     (funcs[n]["end_line"], vram_of(funcs[n]["end_off"]))
                     for n in span_group}
    out = []
    pending_section = None            # a chunk must be opened before next asm
    kept_locals = {}                  # `.L` labels inside dropped spans -> address
    # A chunk that opens off a word boundary (a C object ending 2-aligned) runs only to the
    # next word boundary; asm from there on opens a chunk of its own (split_unaligned_chunks
    # makes the same cut in the linker script). In one section with the odd bytes, every
    # label after them sits at an odd offset, and the assembler rejects any jump or %lo
    # reference to one -- bns.00E000's LIBMCX code without the SDK installed.
    split_at = None
    chunk_start = None                # where the chunk being written opened

    def open_chunk(addr):
        nonlocal split_at, chunk_start
        chunk_start = addr
        out.append(f'.section .text.chunk_{addr:08X}, "ax"')
        if addr % 4 or chunk_end(addr) % 4:
            # a chunk that starts or ends off a word boundary: no auto-
            # alignment of its .word/.short past their address, and no
            # padding of the section's size up to a word
            out.append("    .align 0")
        split_at = (addr + 3) & ~3 if addr % 4 else None

    def split_if_due(addr):
        if split_at is not None and addr is not None and addr >= split_at:
            open_chunk(split_at)
    i = 0
    while i < len(lines):
        if i in drop_by_start:                       # C-matched: drop the span
            end_line, restart = drop_by_start[i]
            # an assembler-local label inside the span can still be the target
            # of asm that stays (MINI3's crt0 `j .L80100DB8` into main(), code
            # the whole-image disassembly prints as data): keep it as an
            # alias of the address-named symbol gen-undefined then defines at
            # its address, so the jump assembles unchanged
            for k in range(i, end_line + 1):
                m = re.match(r"\s*alabel\s+(\.L([0-9A-Fa-f]{8}))\s*$", lines[k])
                if m:
                    kept_locals[m.group(1)] = int(m.group(2), 16)
            pending_section = restart
            i = end_line + 1
            continue
        n_bytes = line_size(lines[i])
        if n_bytes > 1 and lines[i].lstrip().startswith("/*"):
            a0 = line_vram[i]
            k = bisect.bisect_right(cut_starts, a0 + n_bytes - 1) - 1
            partial = [(s, e) for s, e in psyq_cuts[max(k - 3, 0):k + 1]
                       if s < a0 + n_bytes and e > a0 and not (s <= a0 and e >= a0 + n_bytes)]
            if partial:
                # a cut that ends or starts inside one line of the dump (a C
                # object 2-aligned inside a .word): keep its other bytes as
                # .byte, read from the original image
                raw = _orig_reader()(a0, n_bytes)
                for b in range(n_bytes):
                    if in_psyq(a0 + b):
                        pending_section = a0 + b + 1
                        split_at = None
                        continue
                    if pending_section is not None:
                        open_chunk(a0 + b)
                        pending_section = None
                    else:
                        split_if_due(a0 + b)
                    out.append(f"    .byte 0x{raw[b]:02X}")
                i += 1
                continue
        if psyq_dropped(i):                          # Psy-Q: drop by address
            if line_size(lines[i]) > 0:
                pending_section = line_vram[i]        # bytes removed → reopen
                split_at = None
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
            split_at, chunk_start = None, VRAM_BASE
        elif pending_section is not None and line.strip() != "":
            la = label_addr(line)
            addr = la if la is not None else line_vram[i]
            open_chunk(addr)
            pending_section = None
            out.append(wordize_mips3(line))
        else:
            if line.strip():
                la = label_addr(line)
                if line.startswith(("endlabel", "enddlabel")):
                    if la is not None and chunk_start is not None and la < chunk_start:
                        i += 1        # its label is in an earlier chunk: `.size` cannot span
                        continue      # sections, and it is ELF metadata the link discards
                else:
                    split_if_due(la if la is not None else line_vram[i] if line_size(line) else None)
            out.append(wordize_mips3(line))
        i += 1
    out += [f".set {n}, func_{a:08X}" for n, a in sorted(kept_locals.items())]
    (gen_dir / "800_split.s").write_text("\n".join(out) + "\n")

    # ---- write per-unit split asm ----
    for p in units:
        split_c_unit(p, gen_dir / (p.name.replace(".mas.s", "") + "_split.s"),
                     {fn: e - st for st, e, fn in jtbl_ranges}, data_place.get(p))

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
    for start, end, base, sec, nobits in data_items:
        if not nobits:
            carve.append((start, end, "cdata", (base, sec)))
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
        elif kind in ("rodata", "cdata"):
            items.append((kind, start, end, payload))
        else:
            items.append(("psyq", start, end, payload))
        pos = end
    end_vram = vram_of(FILE_BASE + total)
    if pos < end_vram:
        items.append(("chunk", pos, end_vram, None))
    items = split_unaligned_chunks(items)
    # uninitialised data past the end of the file: RAM the image's .bss
    # covers, placed NOLOAD so no byte of it reaches the file
    bss_items = sorted(("bss", s, e, (b, sec)) for s, e, b, sec, nobits in data_items if nobits)
    for (_k, s, _e, (_b, sec)), (_k2, s2, _e2, (_b2, sec2)) in zip(bss_items, bss_items[1:]):
        if s2 < _e:
            sys.exit(f"gen-link: C data {sec} and {sec2} overlap")
    items += bss_items

    # ---- multi-function units: what cc1 wrote must be what the file defines,
    # and the definitions must tile one stretch of the image in source order.
    # Every function still gets its own .text.<name> section at its own
    # address (above), so this is a rule about the SOURCE, not a link need:
    # a file is one of the developers' translation units only if its functions
    # sit back to back in the image, as a linker lays out one object's .text.
    cfunc_end = {n: e for kind, s, e, n in items if kind == "cfunc"}
    by_stem = {s.stem: s for s in src_files()}
    frozen = {ROOT / f for f in json.loads((ROOT / "tools" / "legacy_asm.json").read_text())}
    legacy_at = {addr_of(n): n for src in src_files() if src in frozen
                 for n in unit_functions(src)}
    # a handwritten function (tools/handwritten_asm.json, its source a src/ .s
    # file) stays in the dump, so its span is an asm chunk: bns.007000's
    # Boot_CheckLibCrypt is C around an inline COP0 block kept as assembly, and
    # boot.c, the original file it sits in, runs around it
    hand_end = {}
    for a in _handwritten(IMAGE_KEY):
        for sname, f in span_list:
            if vram_of(f["start_off"]) == a:
                hand_end[a] = vram_of(f["end_off"])
    emitted = {}                         # src -> names, a file's parts together
    for p, names in units.items():
        src = by_stem.get(re.sub(r"\.v\d+$", "", p.name.replace(".mas.s", "")))
        if src is not None:
            emitted.setdefault(src, []).extend(names)
    for src, names in emitted.items():
        if src.suffix != ".c":
            continue                     # handwritten .s unit
        want = unit_functions(src)
        if sorted(want) != sorted(names):
            sys.exit(f"gen-link: {src.relative_to(ROOT)} defines {want} but cc1 emitted "
                     f"{names}; every emitted function must be address-named and non-inline")
        for a, b in zip(want, want[1:]):
            if addr_of(b) <= addr_of(a):
                sys.exit(f"gen-link: {src.relative_to(ROOT)}: {b} comes after {a} in the "
                         "file but before it in the image; order the definitions by address")
        for a, b in zip(want, want[1:]):
            # a frozen legacy unit (tools/legacy_asm.json) keeps its own file,
            # so the original file it belongs to may run around it
            gap = cfunc_end[a]
            while gap in legacy_at or gap in hand_end:
                gap = cfunc_end[legacy_at[gap]] if gap in legacy_at else hand_end[gap]
            if gap != addr_of(b):
                sys.exit(f"gen-link: {src.relative_to(ROOT)}: {a} ends at 0x{cfunc_end[a]:08X} "
                         f"but the next definition, {b}, starts at 0x{addr_of(b):08X}; a "
                         "multi-function file must cover one contiguous run of the image")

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
        elif kind in ("cdata", "bss"):
            # a data object a C unit defines, at the address its name carries
            # (or, for a string literal, the address the original uses)
            sec, src = name[1], f"{BUILD_REL}/obj/{name[0]}.o"
            label = f"{sec} of {name[0]}"
        else:
            sec, src = f".text.{name}", f"{BUILD_REL}/obj/{matched[name]}.o"
            label = name
        noload = " (NOLOAD)" if kind == "bss" else ""
        ld.append(f"    .t_{start:08X} 0x{start:08X}{noload} : {{ {src}({sec}) }}")
        ld.append(f'    ASSERT(. == 0x{end:08X}, "SIZE MISMATCH in {label}: expected end 0x{end:08X}")')
    ld += [
        "    /DISCARD/ : { *(.text) *(.data) *(.rodata) *(.bss) *(.sbss) *(.scommon)",
        "                  *(.reginfo) *(.MIPS.abiflags) *(.mdebug*) *(.pdr) *(.comment)",
        "                  *(.gnu.attributes) *(.note*) *(.options) }",
        "}",
    ]
    (gen_dir / "link.ld").write_text("\n".join(ld) + "\n")

    # ---- map for diff reporting ----
    mapping = {"__header__": {"vram": VRAM_BASE - FILE_BASE, "offset": 0, "size": FILE_BASE, "source": "build/gen/header.s (copied from the original EXE)"}}
    psyq_meta = {f"psyq_{int(a, 16):08X}": v for a, v in
                 (_psyq_link_map() or {}).items()
                 if a != "__gp0__"} if psyq_items else {}
    for kind, start, end, name in items:
        # a switch table shares its function's name, so key it by address or it
        # would overwrite the function's own map entry
        key = (f"jtbl_{start:08X}" if kind == "rodata"
               else f"data_{start:08X}" if kind == "cdata"
               else f"bss_{start:08X}" if kind == "bss"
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
        elif kind in ("cdata", "bss"):
            # a .bss object has an address but no bytes in the file
            source = f"src ({name[0]}.c data {name[1]})"
        else:
            source = str(ASM_DUMP.relative_to(ROOT))
        mapping[key] = {
            "vram": start,
            "offset": start - VRAM_BASE + FILE_BASE,
            "size": end - start,
            "source": source,
        }
    (gen_dir / "map.json").write_text(json.dumps(mapping, indent=1))

    cdata = [i for i in items if i[0] in ("cdata", "bss")]
    print(f"gen-link: {len(matched)} C functions, {len(psyq_items)} Psy-Q SDK modules, "
          f"{sum(1 for i in items if i[0] == 'chunk')} asm chunks, "
          f"image 0x{total:X} bytes")
    print(f"gen-link: C data: {sum(1 for i in cdata if i[0] == 'cdata')} objects "
          f"({sum(e - s for k, s, e, _ in cdata if k == 'cdata')} bytes) in the file, "
          f"{sum(1 for i in cdata if i[0] == 'bss')} uninitialised "
          f"({sum(e - s for k, s, e, _ in cdata if k == 'bss')} bytes) past its end")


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
    psyq_names file; main's for a BNS overlay, which calls into the main EXE). Synthetic labels and names
    found at more than one address are left out. Lets C call SDK functions by their own names
    while undefined symbols stay resolvable."""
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

    # tools/image_hashes.json records the retail file each image must come out as,
    # so the verdict does not rest on orig/ alone (that is only whatever the
    # user's disc held): a rebuild equal to a wrong orig/ still fails here
    want = _image_hash_record()["images"].get(IMAGE_KEY)
    if built == orig:
        print(f"MATCH  {args.built} is byte-identical to {args.orig}")
        print(f"sha1: {hashlib.sha1(built).hexdigest()}")
        if want is None:
            sys.exit(f"report-diff: no recorded hash for image {IMAGE_KEY} in {IMAGE_HASHES.relative_to(ROOT)}")
        have = _hash_record(built)
        if have != {k: want[k] for k in have}:
            print(f"MISMATCH  {args.orig} is not the retail {want['file']}: "
                  f"{IMAGE_HASHES.relative_to(ROOT)} expects sha256 {want['sha256']} ({want['size']:,} bytes), "
                  f"this is sha256 {have['sha256']} ({have['size']:,} bytes) -- check the disc dump's SHA-1",
                  flush=True)
            sys.exit(1)
        print(f"sha256: {have['sha256']} (matches {IMAGE_HASHES.relative_to(ROOT)})")
        return

    print(f"MISMATCH  built {len(built)} bytes vs original {len(orig)} bytes")
    if want is not None and _hash_record(orig) != {k: want[k] for k in ("size", "sha1", "sha256")}:
        print(f"  note: {args.orig} itself is not the retail file {IMAGE_HASHES.relative_to(ROOT)} records")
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
# image-hashes: the committed record of the retail files the build reproduces
# ==============================================================================

IMAGE_HASHES = ROOT / "tools" / "image_hashes.json"


def _hash_record(data):
    return {"size": len(data), "sha1": hashlib.sha1(data).hexdigest(),
            "sha256": hashlib.sha256(data).hexdigest()}


def _image_hash_record():
    if not IMAGE_HASHES.exists():
        sys.exit(f"missing {IMAGE_HASHES.relative_to(ROOT)}")
    return json.loads(IMAGE_HASHES.read_text())


def _image_hash_files():
    """(section, key, path) for every file the record covers: the disc dump,
    the KKIIDDZZ.BNS container, and each buildable image as orig/ holds it
    (the 50 overlays as bns-carve cuts them)."""
    yield "disc", "Ape Escape (Europe).bin", GAME_DIR / "Ape Escape (Europe).bin"
    yield "containers", "bns", ROOT / "orig" / image_by_key("bns")["file"]
    for key in [i["key"] for i in images() if i["key"] != "bns"] + \
            ["bns." + o[2:] for o in json.loads(BNS_SEGMENTS.read_text())["segments"]]:
        yield "images", key, ROOT / "orig" / image_by_key(key)["file"]


def cmd_image_hashes(args):
    """Check orig/ (and the disc dump) against tools/image_hashes.json, or with
    --write regenerate the record from them. Hashes only: no game bytes."""
    if args.write:
        rec = {"_note": IMAGE_HASHES_NOTE, "disc": {}, "containers": {}, "images": {}}
        for section, key, path in _image_hash_files():
            if not path.exists():
                sys.exit(f"image-hashes: {path} is missing (build once, or extract-disc --all)")
            entry = {"file": path.name, **_hash_record(path.read_bytes())}
            rec[section][key] = entry
        IMAGE_HASHES.write_text(json.dumps(rec, indent=1) + "\n")
        print(f"image-hashes: wrote {IMAGE_HASHES.relative_to(ROOT)} "
              f"({len(rec['images'])} images, 1 container, 1 disc)")
        return
    rec = _image_hash_record()
    bad = missing = 0
    for section, key, path in _image_hash_files():
        want = rec[section].get(key)
        if want is None:
            print(f"  NO RECORD  {key}"); bad += 1; continue
        if not path.exists():
            missing += 1; continue
        have = _hash_record(path.read_bytes())
        if have != {k: want[k] for k in have}:
            print(f"  MISMATCH  {key}  {path}: sha256 {have['sha256']}, expected {want['sha256']}")
            bad += 1
    print(f"image-hashes: {bad} mismatched, {missing} not present to check")
    if bad:
        sys.exit(1)


IMAGE_HASHES_NOTE = [
    "The exact retail files this project rebuilds: SHA-1 and SHA-256 (and size) of",
    "the PAL disc dump, the KKIIDDZZ.BNS container, and every image build.sh builds --",
    "the main EXE, the three minigame EXEs and the 50 KKIIDDZZ.BNS overlays as",
    "`ape.py bns-carve` cuts them (trailing sector padding removed). Hashes only,",
    "never game data. build.sh's last step (`ape.py report-diff`) checks the rebuilt",
    "file against this record as well as against orig/, so a match means the retail",
    "bytes, not merely whatever disc was supplied. `ape.py image-hashes` checks",
    "orig/ against it; `--write` regenerates it from a verified orig/ (only ever",
    "needed if an image is added).",
]


# ==============================================================================
# per-function asm from 800.s (cc-config's and progress's fingerprints)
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
    objdiff compares OBJECTS, so it reported an argument mismatch for a
    function that was in fact byte-identical (func_80017E7C, func_80017CF4 and
    func_80051AC4 were scored 1, 1 and 2 instructions off).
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
# by recompiling every matched unit it routed to 2.7.2 with 2.8.1:
# 273 of 312 still matched byte-for-byte, so small leaf functions come out of
# both compilers identically. Only 26 need 2.7.2: 15 in mini3 and 6 in
# bns.0CF000 (both kept on the heuristic), plus 5 strays with explicit
# assignments (three in main, two LIBMCX functions in bns.00E000). Everywhere
# else 2.8.1 already built 2,452 of 2,478 matched units.

CC_CONFIG = {                       # camp -> (compiler dir suffix, cc1 flags)
    "split": ("2.8.1", "-O2 -G0"),
    "macro": ("2.7.2", "-O2 -G8"),
    # gp-relative small data. The minigame overlays were linked in the main
    # EXE's link (their headers carry gp0 = 0 and their entry code never sets
    # $gp), so their scalar globals live in the shared .sbss and every access
    # is `lw/sw x, off($gp)`: 82 of mini1's 141 open functions (84% of its
    # instructions) and 87 of mini2's 175 (67%) -- and not one matched
    # function anywhere, because -G0 can never emit them. cc1
    # -G8 emits `.extern sym, size` for scalars up to 8 bytes and the
    # ASSEMBLER (also -G8, see _as_flags_for) turns their accesses into
    # %gp_rel; link.ld defines _gp per image (images.json "gp"). The unit
    # names each variable by its absolute address (gp + offset), so
    # gen-undefined defines it and ld resolves the offset.
    "gp": ("2.8.1", "-O2 -G8"),
    # first scheduling pass off. Not a compiler camp: 1,923 of the 2,886
    # matched 2.8.1 units NEED sched1, but a handful only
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
    # units compile to the same cc1 output either way).
    # The original hoists in these functions where our default leaves the
    # invariant inside, but NOT everywhere: 42 matched units (37 of them in
    # mini1/mini2) only reproduce with the lower threshold, and sweeping the
    # register count with -ffixed-$fN found no single value that satisfies
    # both sets, so this is a per-function pin, never a default and never
    # routed.
    "hoist": ("2.8.1", "-O2 -G0 -mhard-float"),
    # the same split-addresses-off shape outside gp code: mini3's 2.8.1 units
    # (80108764, 80109C1C, 80109CB4 -- the last two twins) keep each global's
    # `lui`/`%lo` pair together where "split" schedules the halves apart.
    # Pinned per function, never routed.
    "nosplit": ("2.8.1", "-O2 -G0 -mno-split-addresses"),
    # the hoist pin on the macro camp: 2.7.2 -O2 -G8 with -mhard-float, whose
    # loop.c threshold works the same way. mini3's libcd copy (CdControl,
    # CdControlF, CdControlB at 8010DFDC/8010E118/8010E24C -- the retry loop's
    # invariants) matches only this way, and under GNU as rather than maspsx.
    # Their twins in main, mini1 and mini2 are linked from the SDK's own LIBCD
    # objects. Pinned per function, never routed.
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
# (`sink-restores`, `expand-div`) after the family and -G; build.sh
# applies them.
ASSIGNMENT_OPTIONS = ("sink_restores", "expand_div", "assembler_g")
# cc1 flags an assignment may add to any CC_CONFIG camp's flags. The pinned
# flags must be a camp's flags plus (at the end) a subset of these.
#   -fno-delayed-branch   no reorg: every branch delay slot is left to the
#                         assembler, which is what some mini3 targets show
#                         (GNU as swaps in the insn above, or pads a nop). It
#                         also costs reorg's epilogue fill, which the targets
#                         do have, so such a unit runs through `ape.py
#                         dbr-epilogue` (cc-config --assembler prints
#                         `dbr-epilogue`). mini3 80114418.
PIN_CC1_FLAGS = ("-fno-delayed-branch",)
# cc1 flags a pin under an ORIGINAL PsyQ compiler (psyq4.x, see
# PINNED_COMPILERS) may add as well, after the camp's flags:
#   -mmips-as             CC1PSX's MIPS-assembler output mode: `la`/`lw sym`
#                         stay one unsplit assembler macro (what 2.8.1's
#                         -mno-split-addresses gives; CC1PSX 4.1 rejects that
#                         flag). mini3's libcd/libpad SDK code was compiled
#                         this way: mini3 8011295C is byte-identical only as
#                         psyq4.1 -O2 -G0 -mmips-as + gas.
PSYQ_PIN_CC1_FLAGS = ("-mmips-as",)
# `assembler` values an assignment may pin. The -ep families run cc1's output
# through `reorder-epilogue` first (the frame-popping return in reorder form,
# its delay slot left empty), then the named pipeline (gas-ep: mini3 80112894,
# nosplit).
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
# under a pinned compiler pins "assembler_g": "-G8" explicitly.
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
    (in MIXED_CAMP_IMAGES) the target-asm heuristic, which reads the
    function's span of the image dump."""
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
    """The function's target asm: its span of the image dump."""
    if lines is None:
        lines, funcs, _ = parse_800()
    # src/ may use a renamed symbol (Swim_CanDive_80017850) while 800.s still
    # uses the address form, so fall back to matching on the address rather
    # than the name
    key = name
    if key not in funcs:
        want = addr_in_name(name)
        key = next((n for n in funcs
                    if addr_in_name(n) == want), None) if want is not None else None
        if key is None:
            sys.exit(f"cc-config: {name} not found in 800.s (no function at "
                     f"0x{want:08X})" if want is not None else
                     f"cc-config: {name} has no address suffix")
    return func_asm_text(lines, funcs[key])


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


def _asm_line_for(name, lines=None, funcs=None):
    """cc-config --assembler's answer: family, -G and pipeline pins."""
    return " ".join([_asm_config_for(name, lines, funcs),
                     _as_flags_for(name, lines, funcs), *_pipeline_opts_for(name)])


def cmd_cc_config(args):
    config_for = _asm_line_for if args.assembler else _cc_config_for
    if args.name:
        print(config_for(args.name))
        return
    # every src/ unit, for build.sh, keyed by the file's stem; a file whose
    # functions need different configs prints one line per part (unit_parts)
    lines, funcs, _ = parse_800()
    seen = {}
    for src in src_files():
        if src.stem in seen:
            sys.exit(f"cc-config: two units named {src.stem} ({seen[src.stem]} and "
                     f"{src.relative_to(ROOT)}); unit file names must be unique per image")
        seen[src.stem] = src.relative_to(ROOT)
        for key, config, _ in unit_parts(src, lines, funcs):
            print(f"{key} {config[1] if args.assembler else config[0]}")


def unit_parts(src, lines, funcs):
    """How a src/ unit compiles: [(key, (cc-config, assembler line), names)].
    Each function the file defines is looked up on its own (its
    compiler_assignments.json pin, else the image default or heuristic over
    its own span of the dump). A function that sits INSIDE a span spimdisasm
    merged with the one before it has no span of its own and goes with that
    span's config. One config = one part keyed by the file's stem. A file
    whose functions need several configs (one original file the developers
    compiled once, but whose recovered C needs a per-function setting) is
    compiled once per config, as <stem>.v1, <stem>.v2 ... in order of first
    appearance; unit_part_text writes each part's source."""
    if src.suffix == ".c" and not unit_functions(src) and addr_in_name(src.stem) is None:
        # a data-only unit (a .c with no function): nothing but definitions, so
        # no function's config applies; the flags cannot move a byte, every
        # object is placed by the address in its name
        ver, flags = CC_CONFIG["split"]
        return [(src.stem, (f"{ver} {flags}", "gas -G0"), [])]
    names = unit_functions(src) or [src.stem]
    starts = sorted((vram_of(f["start_off"]), n) for n, f in funcs.items())
    span_starts = [a for a, _ in starts]
    groups, last = {}, None
    for n in names:
        a = addr_in_name(n)
        i = bisect.bisect_right(span_starts, a) - 1 if a is not None else -1
        if last is not None and i >= 0 and span_starts[i] != a and \
                vram_of(funcs[starts[i][1]]["end_off"]) > a:
            groups[last].append(n)       # interior of a merged span
            continue
        last = (_cc_config_for(n, lines, funcs), _asm_line_for(n, lines, funcs))
        groups.setdefault(last, []).append(n)
    if len(groups) == 1:
        return [(src.stem, last, names)]
    return [(f"{src.stem}.v{k}", c, ns) for k, (c, ns) in enumerate(groups.items(), 1)]


def unit_part_text(src, keep):
    """The source of one part of a file compiled in parts: the whole file, with
    every address-named definition outside `keep` cut down to its prototype
    (`();` for a K&R one), padded with the newlines it replaced so line
    numbers still match the file. Declarations, types and function order are
    untouched, so each kept function sees exactly what it sees in the file."""
    text = src.read_text()
    for d in reversed(_c_function_spans(text)):
        if d["name"] in keep or addr_in_name(d["name"]) is None:
            continue
        body = text[d["start"]:d["end"]]
        proto = (text[d["start"]:d["open"]] + "()" if d["kr"]
                 else text[d["start"]:d["close"] + 1]) + ";"
        proto += "\n" * (body.count("\n") - proto.count("\n"))
        text = text[:d["start"]] + proto + text[d["end"]:]
    return f'#line 1 "{src.relative_to(ROOT)}"\n' + text


def cmd_units(args):
    """build.sh's unit list: `<key> <source> <directory>` per compile, parts
    of a file compiled in parts written to build/gen/<key>.c."""
    lines, funcs, _ = parse_800()
    gen = BUILD / "gen"
    gen.mkdir(parents=True, exist_ok=True)
    for src in src_files():
        if src.suffix != ".c":
            print(f"{src.stem} {src.relative_to(ROOT)} {src.parent.relative_to(ROOT)}")
            continue
        parts = unit_parts(src, lines, funcs)
        for key, _, names in parts:
            path = src
            if len(parts) > 1:
                path = gen / f"{key}.c"
                path.write_text(unit_part_text(src, set(names)))
            print(f"{key} {path.relative_to(ROOT)} {src.parent.relative_to(ROOT)}")


# Sony's prebuilt Psy-Q SDK libraries ("Library Programs (c) 1993-1997" string;
# the image's only syscall instructions). Known code — named by byte-matching
# the SDK's own .LIB objects (psyq-match, results in tools/psyq_names.json),
# never decompiled.
PSYQ_LIB_RANGE = range(0x80020BE8, 0x80031AA1)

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
    # `bns.<OFFSET>` is one overlay carved out of the KKIIDDZZ.BNS container.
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
        # A carved BNS overlay is a header-less image: nothing precedes its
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
    time -- the same reasoning that made widening the main EXE's candidate
    window free (see cmd_psyq_match). The proof alone is NOT enough for a
    module with no relocations, whose bytes are all there is to check; the
    placement's own start is also checked (_psyq_after_jump)."""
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
        # a carved BNS overlay: no header, and its load address was recovered
        # by `ape.py bns-segments` rather than read off the disc
        t_off, t_addr, t_size = 0, int(img["load"], 16), len(data)
    elif data[:8] != b"PS-X EXE":
        sys.exit(f"disasm: {img['file']} has no PS-EXE header, so its load "
                 f"address is unknown — nothing to disassemble against "
                 f"(KKIIDDZZ.BNS is a container of separately-loaded overlays; "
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
# dump byte for byte (all 47 checked).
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


def _spim_lines(key, flags, own=()):
    """vram -> (indent, text after the comment) from a fresh spimdisasm run.

    `own` lists (vram, size) spans that are disassembled again on their own
    -- just those bytes, at their own address, same flags -- and override the
    whole-image run there. They are functions the whole-image run prints as
    data words: spimdisasm stops looking for function starts for the rest of
    a file at the first data word that decodes as a branch to before the
    section start, and a function inside a span it took for data never gets
    split out, hints or not. The span's run is still a fresh spimdisasm run
    of the disc's bytes, so a layout that uses it carries nothing from the
    game either (see layout_encode)."""
    data, t_off, t_addr, t_size = _layout_geometry(key)
    tools = Path(os.environ.get("APE_TOOLS", Path.home() / "ape-tools"))
    exe = tools / "spimdisasm-venv" / "bin" / "singleFileDisasm"
    if not exe.exists():
        sys.exit(f"asm: {exe} not found (see tools/setup_toolchain.sh)")

    def run(tmp, vram, blob, hints):
        raw = tmp / f"{key}.{vram:08X}.bin"
        raw.write_bytes(blob)
        out_dir = tmp / f"out.{vram:08X}"
        subprocess.run(
            [str(exe), "--endian", "little", "--vram", f"0x{vram:08X}",
             "--instr-category", "r3000gte", "--no-cop0-named-registers",
             *flags, *hints, str(raw), str(out_dir)],
            check=True, stdout=subprocess.DEVNULL)
        res = {}
        for line in sorted(out_dir.glob("*.text.s"))[0].read_text().splitlines():
            m = _LAY_CL.match(line)
            if m:
                res[int(m.group(3), 16)] = (m.group(1), m.group(5))
        return res
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        out = run(tmp, t_addr, data[t_off:t_off + t_size], _spim_hint_flags(key))
        for vram, size in own:
            fo = t_off + vram - t_addr
            out.update(run(tmp, vram, data[fo:fo + size], []))
    return out


def _layout_own_spans(text, fresh):
    """The dump's functions (glabel .. endlabel) whose instructions the
    whole-image run printed as `.word` data: [(vram, size)]."""
    spans, cur = [], None
    for line in text.split("\n"):
        if line.startswith("glabel "):
            cur = []
        elif line.startswith("endlabel ") and cur is not None:
            if cur and any(fresh.get(v, ("", ""))[1].startswith(" .word")
                           and not b.startswith(" .word") for v, b in cur):
                spans.append((cur[0][0], cur[-1][0] + 4 - cur[0][0]))
            cur = None
        elif cur is not None:
            m = _LAY_CL.match(line)
            if m:
                cur.append((int(m.group(3), 16), m.group(5)))
    return spans


def _lay_off(fmt, fo, t_off):
    return f"{fo:X}" if fmt == "file" else f"{fo - t_off:06X}"


def layout_encode(key, text, fmt, flags):
    """A dump's text -> its layout. Exits on any line it cannot derive from
    the disc bytes, rather than storing it."""
    data, t_off, t_addr, _ = _layout_geometry(key)
    fresh = _spim_lines(key, flags)
    # a function the whole-image run printed as data words takes its text from
    # a run of its own bytes (_spim_lines); the head records which, so decode
    # repeats exactly those runs
    own = _layout_own_spans(text, fresh)
    if own:
        fresh = _spim_lines(key, flags, own)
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
    if own:
        head["own"] = [f"{v:08X}+{n:X}" for v, n in own]
    return json.dumps(head, separators=(",", ":")) + "\n" + "\n".join(out) + "\n"


def layout_decode(key, layout):
    """A layout -> the dump's text, from the disc bytes."""
    head, rest = layout.split("\n", 1)
    meta = json.loads(head)
    fmt, renames = meta["fmt"], meta["rename"]
    data, t_off, t_addr, _ = _layout_geometry(key)
    own = [(int(v, 16), int(n, 16)) for v, n in (s.split("+") for s in meta.get("own", []))]
    fresh = _spim_lines(key, meta["flags"], own)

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
        # answer with whatever image was selected last, and a command that reads
        # every image in one run would get the main EXE another image's SDK map.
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
            print(f"psyq: skipping {e}")
            continue
        for modname, lnk in modules:
            try:
                sections, exports, locals_, imports, relocs = _psyq_parse_obj(lnk)
            except ValueError as e:
                print(f"psyq: skipping {lib.name}:{modname} ({e})")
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
# The BNS is a container of sector-aligned overlays with no PS-EXE
# header, and the game loads different overlays into the SAME address slot, so
# there is no single file->vaddr mapping to hand the matcher. The way in is
# that a placement's own bytes carry its address: a jal relocated against
# `sectbase + const` encodes the finished absolute target, so the overlay's
# base is `target - const`, and the relink proof then either confirms that
# address byte-for-byte or throws the placement away. Matching the BNS
# therefore *recovers* load addresses instead of requiring them -- which is
# the thing blocking the image, so the pass is worth running even though the
# BNS carries very little SDK code.


def _psyq_after_jump(exe_bytes, vaddr):
    """True when the code before `vaddr` ends a function: an unconditional
    jump (j, or jr through any register) and its delay slot, then at most a
    few zero words of padding."""
    def word(va):
        b = exe_bytes(va, 4)
        return struct.unpack("<I", b)[0] if b else None

    def jump(w):
        return w is not None and ((w & 0xFC1FFFFF) == 0x00000008
                                  or w >> 26 == 2)

    if jump(word(vaddr - 8)):
        return True
    p = vaddr - 4
    for _ in range(4):
        if word(p) != 0:
            break
        p -= 4
        if jump(word(p)) or jump(word(p - 4)):
            return True
    return False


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
    """The container's overlay boundaries: an overlay is padded with zeros out to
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
# bns-segments: recover where each KKIIDDZZ.BNS overlay loads
# ==============================================================================
# Nothing on the disc records it -- the container has no header and the loader
# assigns each overlay a base at runtime. psyq-match proves an address whenever
# an overlay happens to carry SDK code, but only 2 of the 50 segments do. The
# other 48 come out of the game code itself, on the same principle: a `jal` is
# assembled with its FINISHED absolute target, so under the correct base every
# call that stays inside the segment lands exactly on a function start.
#
# That is a sharp test, not a heuristic. Function starts are ~1.5% of a
# segment's words, so a base satisfying 70 calls at once is not a coincidence,
# and a wrong base is refuted immediately by the calls that miss. The earlier
# whole-file base search failed (6% against a 1.2% control) because it asked
# one base to explain all 50 overlays; asked per segment, the same test answers.
#
# The loader reuses two slots -- an overlay at 0x80136000 and one at 0x8013D000
# are resident together, which is why they call into each other. Candidates are
# those two plus whatever the calls themselves vote for, so a third slot would
# be found rather than forced into one of the known two.

BNS_SLOTS = (0x80136000, 0x8013D000)
BNS_RAM = (0x80130000, 0x80160000)     # addresses an overlay can occupy at all
BNS_SEGMENTS = ROOT / "tools" / "bns_segments.json"


def _bns_used_end(data, start, end):
    """An overlay is zero-padded out to its next 2 KB sector; the padding is not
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

    Measured across all 50 overlays, no segment ever calls a *different*
    resident overlay, so every overlay-RAM target should be its own: hit if it
    lands on a function start under this base, miss if it lands anywhere else.
    Misses are the falsifier, and for a correct base there are almost none.

    `stray` is separate and belongs to no base: targets like 0x8C3C3C3C that
    are not plausible code addresses at all. Those are the segment's DATA being
    read as instructions -- 0x8C3C3C3C alone accounts for 312 of them -- so a
    high stray count measures how much data an overlay carries, not how wrong the
    base is. Scoring against it would reject data-heavy overlays for no reason."""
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
        # against, since function starts are ~1.5% of an overlay's words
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


# Load addresses observed in the running game for overlays too small for the
# call test to place: with the room loaded in PCSX-Redux, the segment's bytes
# sit in RAM at this address.
# Applied only where the call test returns 'unresolved'; a call-test verdict
# that disagrees stops bns-segments, as a relink proof does.
BNS_RUNTIME_LOADS = {
    0x0B7000: 0x80144000,  # room 0x56: 6,560 / 6,572 bytes (3 run-time pointer words differ)
    0x0C3000: 0x8013D000,  # Time Station rooms 0x58 / 0x5A / 0x5B: its handler starts mode 0x15
    0x092000: 0x8013D000,  # room 0x45: 1,823 / 1,844 bytes
    0x0A2800: 0x8013D000,  # room 0x4D: all 968 bytes
    0x0C2000: 0x8013D000,  # room 0x13, Buzz Attack race (game mode 0xB): 3,884 / 3,892 bytes
    # Never loaded by the retail game: seen after pointing D_800AFB10_modeTable entries at their
    # KKIIDDZZ file in RAM, so Game_Main read the file to its mode's overlay address
    0x00C800: 0x80136000,  # file 0x184, mode 7's own entry: all 1,032 bytes ("STAGE0 Demo")
    0x0D9000: 0x80136000,  # file 0x1B0, in no table: 809 / 812 bytes (one run-time pointer word)
}


def cmd_bns_segments(args):
    """Split KKIIDDZZ.BNS into its overlays and recover each one's load address,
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
    print(f"bns-segments: {len(segs)} overlays in {len(data):,} bytes; every "
          f"call that stays inside an overlay must land on a function start")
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
        "Where each KKIIDDZZ.BNS overlay loads, and how we know. Generated by",
        "`ape.py bns-segments` -- do not edit by hand.",
        "",
        "confidence: 'relink' = a Psy-Q module inside it relinked byte-exact at",
        "that address (psyq-match, the strongest proof available); 'proven' =",
        "every call staying inside the overlay lands on a function start, with",
        "hit/miss below; 'likely' = the same test on too few calls to be sure;",
        "'unresolved' = the overlay makes too few internal calls to place;",
        "'runtime' = too few calls, but the overlay's bytes were found at that",
        "address in RAM with its room (or, for two unused overlays, a mode table",
        "entry pointed at its file) loaded in PCSX-Redux (BNS_RUNTIME_LOADS).",
        "",
        "calls_in_ram = hit + miss: calls whose target is an overlay address, so",
        "this overlay's own (no overlay ever calls a different resident overlay).",
        "calls_stray are targets that are not plausible code addresses at all --",
        "0x8C3C3C3C and friends -- i.e. the overlay's DATA read as instructions.",
        "They belong to no base and are not scored; a high count just means the",
        "overlay carries a lot of data.",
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
    instead, and every segment's work lives under src/overlays/<name>/ (the
    name from tools/src_layout.json's bns_dirs, which lists every segment)."""
    off = key.split(".", 1)[1]
    if not BNS_SEGMENTS.exists():
        sys.exit(f"unknown image '{key}' — run `ape.py bns-segments` first, "
                 f"which recovers each KKIIDDZZ.BNS overlay's load address")
    segs = json.loads(BNS_SEGMENTS.read_text())["segments"]
    seg = segs.get(f"0x{off}")
    if seg is None:
        known = ", ".join(f"bns.{k[2:]}" for k in sorted(segs))
        sys.exit(f"unknown BNS segment '{key}' (known: {known})")
    if seg["load"] is None:
        sys.exit(f"{key}: load address unresolved — the overlay makes too few "
                 f"internal calls to place it (see tools/bns_segments.json)")
    name = _src_layout()["bns_dirs"].get(off)
    if name is None:
        sys.exit(f"{key}: no folder in tools/src_layout.json bns_dirs — add one")
    return {"key": key, "src": f"{image_by_key('bns')['src']}/{name}",
            "title": "Overlay",
            "file": f"bns.{off}.bin", "disc_path": "KKIIDDZZ.BNS",
            "blurb": f"KKIIDDZZ.BNS overlay at file offset 0x{off}.",
            "load": seg["load"], "entry": seg["load"], "size": seg["size"],
            "bns_offset": int(off, 16), "words": seg["size"] // 4,
            "funcs": seg["funcs"], "funcs_exact": False, "grid": False,
            "status": f"load address {seg['confidence']}",
            "notes": "Carved out of KKIIDDZZ.BNS by `ape.py bns-carve`."}


def cmd_bns_carve(args):
    """Write orig/bns.<OFFSET>.bin: one overlay's bytes, trailing sector padding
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
                 "4.5's LIB dir)")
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

    # two passes, largest modules first: the first establishes exports and
    # solved data symbols, the second re-tries ambiguous thunks with the richer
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
                # an object's .text starts with a function, so the placement
                # must not start inside one: it has to be a candidate start or
                # follow an unconditional jump, its delay slot and any zero
                # padding (`jr $t2; li $t1; nop` ends a BIOS thunk like
                # LIBAPI:A91, which the start scan does not follow). Without
                # this a reloc-free module is proved by its bytes alone:
                # MINI2's LIBSND:VM_VIB (four `jr $ra; nop` stubs) was
                # accepted 8 bytes early, swallowing a game function's own
                # return, because three game stubs followed it
                if hit % 4:
                    continue
                if hit not in targetset and not _psyq_after_jump(exe_bytes, hit):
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
    # carry that nop and matches under the pin. func_800A0BEC is
    # matched via handwritten asm reproducing the traps verbatim, which is
    # fine here: cmd_progress classifies src/-matched functions before fingerprinting.
    if re.search(r"\bdivu?\s+\$zero, [^\n]*\n"
                 r"\s*/\* \w+ \w+ \w+ \*/\s+bnez\s+[^\n]*\n"
                 r"\s*/\* \w+ \w+ \w+ \*/\s+nop\s*\n"
                 r"\s*/\* \w+ \w+ \w+ \*/\s+break\s+7\b", text):
        return True
    return False


@functools.lru_cache(maxsize=None)
def _src_roots():
    """{repo-relative directory: image key} for every image's src/ root: tools/images.json's "src"
    fields, and one folder per KKIIDDZZ.BNS segment under the container's root, named by
    tools/src_layout.json's bns_dirs (offset -> folder). The container's own root maps to "bns"."""
    roots = {img["src"]: img["key"] for img in images()}
    bns_root = next(d for d, k in roots.items() if k == "bns")
    for off, name in _src_layout()["bns_dirs"].items():
        roots[f"{bns_root}/{name}"] = f"bns.{off}"
    return roots


def src_image_of(rel):
    """Image key of a repo-relative path under src/ (a file or a directory), or None. A path inside
    a BNS overlay's folder is that segment's image (bns.<OFFSET>), found through bns_dirs rather
    than parsed out of the folder name."""
    roots = _src_roots()
    parts = rel.split("/")
    for n in range(len(parts), 1, -1):
        k = roots.get("/".join(parts[:n]))
        if k is not None:
            return k
    return None


# Where a src/ file belongs, for `src-layout`. Paths an image used before a move
# are still recognised, so a renamed directory is found and moved too: the
# minigames' earlier folders, and the older layout (src/main, and
# src/bns/<OFFSET>[_name] with the offset leading every overlay folder).
_LEGACY_SRC_DIRS = {"src/minigames/ski_kidz_racing": "mini1", "src/minigames/specter_boxing": "mini2",
                    "src/minigames/banana": "mini3", "src/main": "main", "src/bns": "bns"}
_LEGACY_BNS_DIR_RE = re.compile(r"^src/bns/([0-9A-F]{6})(?:_[a-z0-9_]+)?$")


def _src_owner(rel_dir):
    """(image key, image root) for a repo-relative directory under src/, or None."""
    roots = _src_roots()
    parts = rel_dir.split("/")
    for n in range(len(parts), 1, -1):
        d = "/".join(parts[:n])
        if d in roots:
            return roots[d], d
        m = _LEGACY_BNS_DIR_RE.match(d)
        if m:
            return f"bns.{m.group(1)}", d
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
    location, and repo-relative mentions (`src/game/Foo.c`, `src/minigames/ski_kidz_racing`) are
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
            # a multi-function file (projectile.c) is filed by its first
            # function's name, as if it were still that function's own file
            stem = p.stem
            if addr_in_name(stem) is None and p.suffix == ".c":
                stem = next(iter(unit_functions(ROOT / p)), stem)
            # ... unless src_layout.json's "files" names its folder outright
            group = (_src_layout().get("files", {}).get("bns" if key.startswith("bns.") else key, {})
                     .get(p.name) or _src_group(key, stem))
            if group is False:
                unknown.add(f"{key}: {stem.split('_', 1)[0]}")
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
    frozen = set(json.loads((ROOT / "tools" / "legacy_asm.json").read_text()))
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
        if rel.startswith("tools/asm_layout/") or back.get(rel, rel) in frozen:
            continue        # generated dumps, and the frozen sources whose sha256 tools/legacy_asm.json pins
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


# ==============================================================================
# progress: regenerate the disc chart, per-image bars + the function grid
# ==============================================================================
# One cell per 800.s function in address order: green = matched (C in src/),
# gray outline = open, builds with GCC 2.7.2, purple outline = open, builds
# with GCC 2.8.1, blue = Psy-Q library code (to be signature-named), amber =
# handwritten assembly (tools/handwritten_asm.json: crt0 entries and COP0
# code no compiler emits), which stays asm and counts as done in its own class.
# The command writes a DISC chart (a bar per image, weighted by function count)
# and, under CELL_DIR, the main EXE's own four-way bar, sitting with the grid it
# describes. Keeping them apart is the point: the README's headline
# number has to be the disc's, not the one image that happens to be furthest
# along. The grid itself is inline HTML in README.md between the markers, one <img> per
# function, so GitHub's renderer gives every cell a hover tooltip (name ·
# status) and matched cells link to their src/ file (the other classes have no
# per-function file on GitHub — the asm dumps are generated, not committed). The
# <sub> wrapper is what keeps the grid dense: GitHub's stylesheet gives sub
# line-height:0, so row pitch is the 14px cell image height instead of the
# README's 24px text line-height. GitHub's sanitizer keeps exactly this markup
# (a/img/sub/br, title attrs, relative hrefs) — verified via the /markdown API.
# build.sh runs this after every verified build, but only in the main checkout
# and only where the maintainers' evidence tree exists.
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
CELL_FILE = {"m": "m", "o": "o", "s": "s", "p": "p", "P": "sdk", "c": "sdkc",
             "h": "hand"}  # macOS is
# case-insensitive: P.svg would silently overwrite p.svg
CELL_RECTS = {
    "m": '<rect x="1" y="1" width="12" height="12" rx="2" fill="#3fb950"/>',
    "o": '<rect x="1.5" y="1.5" width="11" height="11" rx="2" fill="none" stroke="#80808066"/>',
    "s": '<rect x="1.5" y="1.5" width="11" height="11" rx="2" fill="none" stroke="#a371f7aa"/>',
    "p": '<rect x="1" y="1" width="12" height="12" rx="2" fill="#58a6ff59"/>',
    "P": '<rect x="1" y="1" width="12" height="12" rx="2" fill="#58a6ff"/>',
    "c": '<rect x="1" y="1" width="12" height="12" rx="2" fill="#1f6feb"/>',
    "h": '<rect x="1" y="1" width="12" height="12" rx="2" fill="#d29922"/>',
}
STATUS_LABEL = {"m": "matched", "o": "open (GCC 2.7.2)",
                "s": "open (GCC 2.8.1)",
                "p": "Psy-Q library code identified by a relink proof, built from the asm dump",
                "P": "linked from Psy-Q SDK 4.5 objects",
                "c": "Psy-Q SDK code written as C (no Sony object on hand matches its bytes)",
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
    offset, because the 43 overlays share address slots -- so a segment's rows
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
    container: its carved overlays are separate images with their own asm dumps,
    and the row covers all of them end to end."""
    if img["key"] != "bns":
        return [img["key"]]
    return [k for k in dump_keys() if k.startswith("bns.")]


def _cells_for_row(img):
    """(cells, counts) for one images.json row -- one cell per function in the
    image's own disassembly, in address order.

    Classes: m = the game's own code decompiled by us (C in src/), c = Sony's
    Psy-Q SDK code that we wrote as C (_sdk_in_c: MINI3's src/.../psyq/, where
    no SDK object on hand matches), P = linked from Psy-Q SDK 4.5
    objects, p = Psy-Q library code not yet linked, h = handwritten assembly
    (tools/handwritten_asm.json), s/o = open game code, split by which
    compiler its codegen needs. Every image is enumerated from its own
    asm dump, so the function totals here are exact -- images.json's `funcs` is
    a `jr $ra` count that overestimates by ~9%."""
    cells, counts = [], {"m": 0, "c": 0, "o": 0, "s": 0, "p": 0, "P": 0, "h": 0}
    for key in _segment_keys(img):
        try:
            select_image(key)
        except SystemExit:
            continue                       # not carved/disassembled yet
        lines, funcs, _ = parse_800()
        by_addr, ext, hand = src_by_addr(), _sdk_extents(key), _handwritten(key)
        names = _psyq_json(key, "names")
        # gen-link relinks a module only when no C function sits inside it (C
        # wins, _psyq_carveouts); the rest of such a module is identified by its
        # relink proof but still built from the asm dump: "Psy-Q asm", not "linked"
        c_addrs = sorted(by_addr)
        dump_ext = [(lo, hi) for lo, hi in ext
                    if bisect.bisect_left(c_addrs, lo) < bisect.bisect_left(c_addrs, hi)]
        for n, f in sorted(funcs.items(), key=lambda kv: kv[1]["start_off"]):
            vram, addr = vram_of(f["start_off"]), addr_in_name(n)
            if addr in by_addr:
                c = "c" if _sdk_in_c(by_addr[addr], vram, names) else "m"
            elif any(lo <= vram < hi for lo, hi in dump_ext):
                c = "p"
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


def _sdk_in_c(src, vram, names):
    """Is this C function Sony's library code rather than the game's? Sony code
    written as C lives in a psyq/ folder (MINI3's src/minigames/banana/psyq/,
    PsyQ 4.1 objects that cannot be relinked there); a C file at an address
    psyq-match named is Sony's too, wherever it sits. Neither is the game's
    own code, so neither counts as "decompiled"."""
    return "psyq" in src.parts or f"0x{vram:08X}" in names


def _stat(img, counts):
    """One row of the progress table.

    `done` counts Psy-Q SDK functions alongside the decompiled ones, because
    they ARE done -- linked from the shipped 4.5 objects on a byte-exact relink
    proof. They are simply done by linking rather than by decompiling, so they
    stay a segment of their own everywhere they appear, never merged into the
    green. Handwritten assembly (`hand`) is done the same way: it stays asm by
    nature, so it is its own segment too. Sony code that this project wrote
    as C (`sdk_c`, MINI3) is done and is real work, but it is Sony's library,
    not the game: its own segment, so "decompiled" (`matched`) means the
    game's own code only. `game` is the game's code -- everything else."""
    total = sum(counts.values())
    sdk = counts["P"] + counts["p"]
    sdk_c = counts["c"]
    hand = counts["h"]
    return {"img": img, "counts": counts, "total": total, "sdk": sdk,
            "sdk_c": sdk_c, "hand": hand, "matched": counts["m"],
            "game": total - sdk - sdk_c - hand,
            "done": counts["m"] + sdk_c + sdk + hand}


# ------------------------------------------------------------------ svg pieces
# Both charts are plain <img>-embedded SVG, so they get no CSS from the page and
# no hover: every colour has to read on GitHub's light AND dark background. That
# rules out near-black/near-white text (#8b949e is the mid grey that works on
# both) and means the "remaining" track is an alpha grey over whatever is behind
# it rather than a flat fill.
BAR_W = 770                       # == the function grid's width (55 cells x 14px)
C_MATCH, C_SDK, C_HAND, C_TRACK = "#3fb950", "#58a6ff", "#d29922", "#80808026"
# Sony's code written as C is the SDK blue, darker (GitHub's own emphasis blue):
# ~4.8:1 on white and ~3.9:1 on the dark theme, and clearly apart from #58a6ff
C_SDK_C = "#1f6feb"
SVG_STYLE = [
    ".f rect{width:10px;height:10px;rx:2}",
    ".m{fill:#3fb950}",
    ".o{fill:none;stroke:#80808066}",
    ".s{fill:none;stroke:#a371f7aa}",
    ".p{fill:#58a6ff59}",
    ".P{fill:#58a6ff}",
    ".c{fill:#1f6feb}",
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
    sdk_c = sum(s["sdk_c"] for s in stats)
    sdk = sum(s["sdk"] for s in stats)
    hand = sum(s["hand"] for s in stats)
    total = sum(s["total"] for s in stats)
    done = matched + sdk_c + sdk + hand

    svg = _svg_open(BAR_W, height, "decompilation progress, whole disc")
    svg += [f'<text x="0" y="15">whole disc · {done:,} / {total:,} · '
            f'{_pct(done, total)}</text>',
            f'<text x="{BAR_W}" y="15" text-anchor="end" class="sub">'
            f'{matched:,} decompiled · {sdk_c:,} Psy-Q SDK in C · {sdk:,} Psy-Q SDK · '
            f'{hand:,} handwritten asm</text>']
    svg += _bar("d", 0, 24, BAR_W, 8,
                [(matched, total, C_MATCH), (sdk_c, total, C_SDK_C), (sdk, total, C_SDK),
                 (hand, total, C_HAND)])

    widest = max(s["total"] for s in stats)
    for i, s in enumerate(stats):
        y = rows_y + i * row_h
        w = track_max * s["total"] / widest
        svg.append(f'<text x="0" y="{y + 14}" class="mono">{s["img"]["file"]}</text>')
        svg += _bar(f"b{i}", track_x, y + 5, w, 10,
                    [(s["matched"], s["total"], C_MATCH),
                     (s["sdk_c"], s["total"], C_SDK_C),
                     (s["sdk"], s["total"], C_SDK),
                     (s["hand"], s["total"], C_HAND)])
        pct = f'{_pct(s["done"], s["total"])}' if s["done"] else "—"
        svg.append(f'<text x="{BAR_W}" y="{y + 14}" text-anchor="end">{pct}</text>')
        svg.append(f'<text x="{BAR_W - 58}" y="{y + 14}" text-anchor="end" class="sub">'
                   f'{s["done"]:,} / {s["total"]:,}</text>')

    svg += _legend([("m", "decompiled"), ("c", "Psy-Q SDK in C"), ("P", "Psy-Q SDK"),
                    ("h", "handwritten asm"),
                    ("r", "remaining")],
                   rows_y + row_h * len(stats) + leg_gap)
    svg.append("</svg>")
    return "\n".join(svg) + "\n"


def _image_bar_svg(key, counts, psyq_named):
    """One image's own bar, sized to sit directly above its function grid."""
    total = sum(counts.values())
    sdk = counts["P"] + counts["p"]
    game = total - sdk - counts["c"] - counts["h"]
    done = counts["m"] + counts["c"] + sdk + counts["h"]
    bar_y, leg_y = 24, 42

    svg = _svg_open(BAR_W, leg_y + 14, f"decompilation progress, {key}")
    svg += [f'<text x="0" y="15">{done:,} / {total:,} · {_pct(done, total)}</text>',
            f'<text x="{BAR_W}" y="15" text-anchor="end" class="sub">'
            f'{_pct(counts["m"], game)} of the game code written</text>'
            if game else '']
    svg += _bar(f"r{key}", 0, bar_y, BAR_W, 8,
                [(counts["m"], total, C_MATCH), (counts["c"], total, C_SDK_C), (sdk, total, C_SDK),
                 (counts["h"], total, C_HAND), (counts["o"], total, None), (counts["s"], total, "#80808045")])

    items = [(c, label) for c, label in
             (("m", f"decompiled {counts['m']:,}"),
              ("c", f"Psy-Q SDK in C {counts['c']:,}"),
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
            if c in "mch" and src is not None:
                # the src file may carry a renamed symbol; link to the real file
                # and show that name, or the link 404s after any rename
                sname = src_func_name(src, addr)
                if sname != n:
                    tip = f"{sname} ({n}) · {STATUS_LABEL[c]}"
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
    disc_sdk_c = sum(s["sdk_c"] for s in stats)
    disc_sdk = sum(s["sdk"] for s in stats)
    disc_hand = sum(s["hand"] for s in stats)
    disc_dump = sum(s["counts"]["p"] for s in stats)

    def sdk_cell(n, dump, bold=""):
        # Psy-Q code gen-link does not relink (its module holds C functions too)
        # is identified, but its bytes still come from the asm dump: say so
        return (f"{bold}{n:,}{bold}" if not dump
                else f"{bold}{n:,}{bold} ({dump:,} built from the dump)")

    for s in stats:
        img = s["img"]
        pct = f"**{_pct(s['done'], s['total'])}**" if s["done"] else "—"
        name = (f"[`{img['file']}`]({GRID_DIR}/{s['key']}.md)" if s["key"] in grids
                else f"`{img['file']}`")
        rows.append(f"| {name} | {img.get('short', img['title'])} | {s['total']:,} | {s['matched']:,} "
                    f"| {s['sdk_c']:,} | {sdk_cell(s['sdk'], s['counts']['p'])} | {s['hand']:,} | {pct} |")

    rows.append(f"| **whole disc** | | **{disc_total:,}** "
                f"| **{disc_matched:,}** | **{disc_sdk_c:,}** | {sdk_cell(disc_sdk, disc_dump, '**')} "
                f"| **{disc_hand:,}** "
                f"| **{_pct((disc_matched + disc_sdk_c + disc_sdk + disc_hand), disc_total)}** |")
    table = ["| file | what it is | functions | decompiled | Psy-Q SDK in C | Psy-Q SDK "
             "| handwritten asm | done |",
             "|---|---|---|---|---|---|---|---|"] + rows
    return ("![Decompilation progress](docs/images/progress.svg)\n\n"
            + "\n".join(table) + "\n\n"
            + ("Psy-Q SDK functions \"built from the dump\" are Sony code identified by a relink "
               "proof whose module also holds functions decompiled to C, so the build assembles "
               "them from the disassembly instead of relinking Sony's object.\n\n"
               if disc_dump else "")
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
        + (f", {s['sdk_c']:,} Psy-Q SDK code written as C" if s["sdk_c"] else "")
        + (f", {s['counts']['P']:,} linked from the Psy-Q SDK" if s["counts"]["P"] else "")
        + (f", {s['counts']['p']:,} Psy-Q SDK code identified by a relink proof but built from "
           "the asm dump" if s["counts"]["p"] else "")
        + (f", {s['hand']:,} handwritten assembly." if s["hand"] else "."), "",
        "One cell per function, in address order. Hover for the name; a green cell "
        "(or dark blue: Sony's code, written as C) links to its C source. Generated by `ape.py progress` — do not edit.", "",
        f"![{img['file']} progress](../../{CELL_DIR}/{grids[s['key']][0]})", "",
        grids[s["key"]][1], "",
        "[← back to the README](../../README.md)", ""])


def cmd_progress(args):
    """Regenerate the disc progress chart, the per-image bars and the README block.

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
        readme = readme.replace("![Decompilation progress](docs/images/progress.svg)", block, 1)
    readme_path.write_text(readme)
    select_image(saved)

    matched = sum(s["matched"] for s in stats)
    sdk_c = sum(s["sdk_c"] for s in stats)
    sdk = sum(s["sdk"] for s in stats)
    hand = sum(s["hand"] for s in stats)
    total = sum(s["total"] for s in stats)
    game = sum(s["game"] for s in stats)
    done = matched + sdk_c + sdk + hand
    dump = sum(s["counts"]["p"] for s in stats)
    print(f"progress: {done:,} / {total:,} ({_pct(done, total)}) "
          f"across {len(stats)} images — {matched:,} decompiled, {sdk_c:,} Psy-Q SDK "
          f"in C, {sdk - dump:,} Psy-Q "
          f"linked, {dump:,} Psy-Q built from the dump, {hand:,} handwritten asm, "
          f"{game - matched:,} left -> {args.out} + README")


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
# Functions are every C function per image and address: the grid cells plus any function the
# disassembler merged into the span of the one before it (it has no cell of its own).
# The name ledger is VERIFIED_TSV (kind, image, key, level, evidence, note),
# local to the maintainers and not shipped. Keys survive renames: a function or
# global is keyed by address, a struct field by Struct+0xOFFSET (or Struct.name
# when the header gives no offset). Coverage comes from COVERAGE_DIR.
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
    """{(kind, image, key): (level, protected name, evidence)} from VERIFIED_TSV."""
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
    """Write FIELD_USES_TSV: every (struct, field) that some C file reads or writes by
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
    belongs to the image whose files use it: BNS overlays (and the minigames) reuse load addresses, so the
    same address is a different global in each of them."""
    def img_of(rel):
        return src_image_of(rel) or "main"       # include/ and loose files count as main's
    out, headers, named_in = {}, {}, {}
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
                named_in.setdefault((a, n), set()).add(key)
    for a, names in headers.items():   # belongs to the images whose files use it, not to main
        for n in names:
            # the images whose files use it by this name; only when none does, every image that uses the
            # address (another overlay's object at the same address, written as a bare D_ADDR, is not this one)
            users = named_in.get((a, n)) or [k for k in out if k[1] == a] or [("main", a)]
            for k in users:
                out.setdefault(k, set()).add(n)
    return out


def _verified_counts():
    led, seen = _verified_ledger(), _coverage_seen()
    funcs = dict.fromkeys(V_LEVELS, 0)
    saved = IMAGE_KEY
    for img in images():
        cells, _ = _cells_for_row(img)
        # a C function inside a span the disassembler merged with the one
        # before it has no cell of its own, but it is a function with a name
        starts = {(key, addr_in_name(n)) for n, _, _, key in cells}
        extra = []
        for key in _segment_keys(img):
            try:
                select_image(key)
            except SystemExit:
                continue
            extra += [(name, "m", path, key) for addr, (name, path) in src_funcs_by_addr().items()
                      if (key, addr) not in starts]
        for n, c, src, key in cells + extra:
            addr = addr_in_name(n)
            a = f"{addr:08X}" if addr is not None else ""
            name = src_func_name(src, addr) if src is not None else n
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
    """Every name-ledger entry names the exact name it vouches for (column 6). A name that no longer
    matches has been overridden without its evidence: list them. Renaming one on purpose means updating
    its entry in the same commit, with the evidence that replaces the old one."""
    led, bad = _verified_ledger(), []
    fields = {key: f"{st}.{name}" for st, key, name in _header_fields()}
    funcs = {}
    for img in images():
        for key in _segment_keys(img):
            try:
                select_image(key)
            except SystemExit:
                continue
            for a, (name, _p) in src_funcs_by_addr().items():
                funcs[(key, f"{a:08X}")] = re.sub(r"_[0-9A-F]{8}$", "", name)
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
    """Regenerate the name-verification chart and the README's table (see the block comment above)."""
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
    block = (VERIFY_BEGIN + "\n![Names verified](docs/images/verified.svg)\n\n" + "\n".join(head + body) + "\n" + VERIFY_END)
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
# data-init: C definitions for the image's data, rendered from the original bytes
# ==============================================================================
# A global the C declares `extern` (D_800A6B90_cardIconClut) still has its bytes
# in the asm dump. data-init turns the declaration into a definition in the file
# that owns it, with an initialiser read from the original image and shaped by the
# declared type (clang's view of the file: field offsets, element types), so the
# build places the object at its address (place_unit_data) and the dump stops
# emitting it. It writes only what it can type honestly: a struct with non-zero
# padding, a bitfield, a union whose first member does not cover it, a float, or a
# pointer to something the file has no name for is reported and left extern.

RE_EXTERN_LINE = re.compile(r"^extern\s+(?P<decl>[^;()=]*?)\s*;[ \t]*(?P<cmt>//[^\n]*)?$", re.M)
RE_DECLARATOR = re.compile(r"^(?P<type>.*?)\b(?P<name>D_(?P<addr>[0-9A-F]{8})(?:_\w+)?)\s*(?P<arr>(?:\[[^\]]*\])*)$")
DATA_BLOCK_OLD = ("// Data only this file uses. It lives in the image's disassembly: the game's data is "
                  "not decompiled yet.")
DATA_BLOCK_NEW = ("// Data only this file uses. A definition here is placed at its original address; "
                  "what is still extern\n// lives in the image's disassembly.")


class DataInitSkip(Exception):
    pass


class _CTypes:
    """The types of one translation unit, from clang's JSON AST."""
    INTS = {"char": (1, True), "signed char": (1, True), "unsigned char": (1, False),
            "short": (2, True), "unsigned short": (2, False), "int": (4, True),
            "unsigned int": (4, False), "long": (4, True), "unsigned long": (4, False),
            "short int": (2, True), "short unsigned int": (2, False), "long int": (4, True),
            "long unsigned int": (4, False), "unsigned": (4, False), "signed": (4, True),
            "long long": (8, True), "unsigned long long": (8, False)}

    def __init__(self, ast):
        self.records, self.by_tag, self.typedefs, self.vars, self.funcs = {}, {}, {}, {}, {}

        def walk(n, parent=None):
            k = n.get("kind")
            if k == "RecordDecl" and n.get("completeDefinition"):
                self.records[n["id"]] = n
                if n.get("name"):
                    self.by_tag[f"{n.get('tagUsed', 'struct')} {n['name']}"] = n
            elif k == "TypedefDecl":
                self.typedefs[n["name"]] = n
            elif k == "VarDecl" and parent == "top":
                self.vars[n["name"]] = n
            elif k == "FunctionDecl" and parent == "top":
                self.funcs.setdefault(n["name"], []).append(n)
            for c in n.get("inner", ()):
                walk(c, "top" if k == "TranslationUnitDecl" else k)
        walk(ast)

    @staticmethod
    def _decl_id(tree):
        """The RecordDecl id a type tree (a TypedefDecl's inner) names, if any."""
        for n in tree:
            if n.get("kind") == "RecordType":
                return n.get("decl", {}).get("id")
            r = _CTypes._decl_id(n.get("inner", ()))
            if r:
                return r
        return None

    def resolve(self, t, anon=None):
        """A type string -> ('int', size, signed) | ('char',) | ('ptr', pointee)
        | ('array', elem, count|None) | ('record', node) | ('float', size)."""
        t = re.sub(r"\b(const|volatile)\b", "", t).strip()
        t = re.sub(r"\s+", " ", t)
        m = re.match(r"^([^\[]*?)\s*\[(\d*)\](.*)$", t)
        if m and "(" not in m.group(1):
            return ("array", self.resolve(m.group(1) + m.group(3), anon),
                    int(m.group(2)) if m.group(2) else None)
        if t.endswith("*") or "(*" in t:
            return ("ptr", t[:-1].strip() if t.endswith("*") else t)
        if t.startswith(("struct ", "union ")):
            if "(unnamed" in t or "(anonymous" in t:
                if anon is None:
                    raise DataInitSkip(f"anonymous record {t}")
                return ("record", anon)
            if t not in self.by_tag:
                raise DataInitSkip(f"incomplete type {t}")
            return ("record", self.by_tag[t])
        if t.startswith("enum "):
            return ("int", 4, True)
        if t == "char":
            return ("char",)
        if t in self.INTS:
            return ("int",) + self.INTS[t]
        if t in ("float", "double", "long double"):
            return ("float", 8 if t != "float" else 4)
        if t == "void":
            return ("void",)
        if t in self.typedefs:
            td = self.typedefs[t]
            rid = self._decl_id(td.get("inner", ()))
            ty = td.get("type", {})
            under = ty.get("desugaredQualType") or ty.get("qualType")
            if rid and rid in self.records and (under == t or "(unnamed" in under
                                                or under.startswith(("struct", "union"))):
                return ("record", self.records[rid])
            if under and under != t:
                return self.resolve(under, anon)
        raise DataInitSkip(f"unknown type {t}")

    def canon(self, t):
        """A type string with every typedef spelled out, for comparing two types."""
        for _ in range(8):
            def sub(m):
                td = self.typedefs.get(m.group(0))
                if td is None:
                    return m.group(0)
                u = td.get("type", {}).get("qualType", m.group(0))
                return u if u != m.group(0) else m.group(0)
            new = re.sub(r"(?<!struct )(?<!union )(?<!enum )\b[A-Za-z_]\w*\b", sub, t)
            if new == t:
                break
            t = new
        t = re.sub(r"\b(const|volatile)\b", "", t)
        return re.sub(r"\s+", " ", re.sub(r"\s*([(),*\[\]])\s*", r"\1", t)).strip()

    def fields(self, rec):
        """[(name, type)] of a record, anonymous member records resolved."""
        out, last = [], None
        for c in rec.get("inner", ()):
            if c.get("kind") == "RecordDecl":
                last = c if c.get("completeDefinition") else last
            elif c.get("kind") == "FieldDecl":
                ty = c.get("type", {})
                t = ty.get("desugaredQualType") or ty.get("qualType")
                r = self.resolve(t, last)
                if c.get("isBitfield"):
                    width = next(int(i["value"]) for i in c["inner"] if "value" in i)
                    r = ("bitfield", r[1] if r[0] == "int" else 1, width)
                out.append((c.get("name", ""), r))
            elif "Attr" in c.get("kind", "") and c.get("kind") != "MaxFieldAlignmentAttr":
                raise DataInitSkip(f"record attribute {c['kind']}")
        return out

    def layout(self, ty):
        """(size, align) of a resolved type; arrays of unknown length size 0."""
        k = ty[0]
        if k == "int":
            return ty[1], ty[1]
        if k == "char":
            return 1, 1
        if k == "ptr":
            return 4, 4
        if k == "float":
            return ty[1], ty[1]
        if k == "array":
            es, ea = self.layout(ty[1])
            return es * (ty[2] or 0), ea
        if k == "record":
            fs, off, al = self.fields(ty[1]), 0, 1
            union = ty[1].get("tagUsed") == "union"
            size, bit = 0, None       # bit: the next free bit while inside a run of bitfields
            for _n, f in fs:
                if f[0] == "bitfield":
                    # a run packs into storage units of its declared type, never across one
                    unit, w = f[1] * 8, f[2]
                    al = max(al, f[1])
                    if union:
                        size = max(size, (w + 7) // 8)
                        continue
                    bit = off * 8 if bit is None else bit
                    if w == 0 or bit // unit != (bit + w - 1) // unit:
                        bit = (bit + unit - 1) // unit * unit
                    bit += w
                    off = (bit + 7) // 8
                    continue
                bit = None
                fsz, fal = self.layout(f)
                al = max(al, fal)
                if union:
                    size = max(size, fsz)
                else:
                    off = (off + fal - 1) // fal * fal + fsz
            size = size if union else off
            return (size + al - 1) // al * al, al
        raise DataInitSkip(f"no layout for {ty[0]}")


def _reads_as_text(text):
    """A byte table (not declared char, not named _str) that is really ASCII text: printable,
    with words in it (a space, a dot, a backslash, a printf conversion, or a lowercase word),
    never the game font's codes, which also land in the printable range ("!4CDA=", "jklmnoz{|}")."""
    if len(text) < 4 or not all(0x20 <= b < 0x7F or b in (9, 10) for b in text):
        return False
    t = text.decode("ascii")
    if sum(c.isalpha() for c in t) < 2 or any(c in "{|}" for c in t):
        return False
    if "%" in t and not re.search(r"%[-+ #0-9.]*l?[dsxXcuip]", t):
        return False
    return bool(re.search(r"[ .\\]|%[-+ #0-9.]*l?[dsxXcuip]|[a-z]{4}", t))


def _c_string(raw, force=False):
    """A C string literal for raw bytes (no NUL), or None if they do not read as text
    (`force`: the name says it is a string, in the game font's own codes). Bytes outside
    printable ASCII become 3-digit octal escapes (Shift-JIS stays exact)."""
    if not raw:
        return '""'
    text = sum(1 for b in raw if 0x20 <= b < 0x7F or b in (9, 10))
    sjis = sum(1 for b in raw if b >= 0x80)
    if not force and (text + sjis != len(raw) or text == 0 and sjis < 2):
        return None
    out = []
    for b in raw:
        c = chr(b)
        if c == '"' or c == "\\":
            out.append("\\" + c)
        elif c == "\n":
            out.append("\\n")
        elif c == "\t":
            out.append("\\t")
        elif 0x20 <= b < 0x7F:
            out.append(c)
        else:
            out.append(f"\\{b:03o}")
    return '"' + "".join(out) + '"'


def _wrap_list(items, indent, width=116, lead=0):
    """`{ a, b, ... }` broken over lines at `width`; `lead` is what precedes it on its first line."""
    one = "{ " + ", ".join(items) + " }"
    if len(one) + max(indent, lead) <= width and "\n" not in one:
        return one
    pad = " " * (indent + 4)
    rows, cur = [], ""
    for it in items:
        if "\n" in it:
            if cur:
                rows.append(cur.rstrip())
                cur = ""
            rows.append(it + ",")             # its own lines carry their indent
            continue
        piece = it + ", "
        if cur and len(pad) + len(cur) + len(piece) > width:
            rows.append(cur.rstrip())
            cur = ""
        cur += piece
    if cur:
        rows.append(cur.rstrip())
    return "{\n" + "\n".join(pad + r for r in rows) + "\n" + " " * indent + "}"


class _DataRenderer:
    def __init__(self, types, read, symbols, literal_ok, sugar=None, img_end=0):
        self.t, self.read, self.symbols, self.literal_ok = types, read, symbols, literal_ok
        self.sugar = sugar or {}          # desugared pointer type -> the name the file uses
        self.raw_high = IMAGE_KEY == "main"
        self.textual = False              # the object's name says it is a string (D_..._str...)
        self.load_field, self.img_end = False, img_end
        self.extern_targets, self.is_data = None, lambda _v: False
        self.literals = []

    def num(self, v, size, signed):
        if signed and v >= 1 << (8 * size - 1):
            v -= 1 << (8 * size)
        if signed or 0 <= v < 0x100:
            return str(v)
        return f"0x{v:X}"

    def ptr(self, pointee, v):
        if v == 0:
            return "0"
        hits = self.symbols.get(v)
        if hits:
            name, kind, is_array, tstr = hits[0][:4]
            if kind == "func":
                # a table whose functions do not all have the element's exact
                # type: the original needed the same cast to compile cleanly
                want = self.t.canon(pointee.replace("(*)", ""))
                same = all(self.t.canon(ft) == want for ft in tstr)
                return name if same or pointee == "void" else f"({self.sugar.get(pointee, pointee)}){name}"
            ref = name if is_array else f"&{name}"
            pt = re.sub(r"\b(const|volatile)\b", "", pointee).strip()
            return ref if pt in ("void", tstr) else f"({pointee} *){ref}"
        pt = re.sub(r"\b(const|volatile)\b", "", pointee).strip()
        cast = f"({self.sugar.get(pointee, pointee)})" if "(*" in pointee else f"({pointee} *)"
        # the scratchpad, and (from the main EXE) the overlay area: RAM no image
        # here names, reached by its address as the game's own code does
        if 0x1F800000 <= v < 0x1F800400 or (self.raw_high and v >= 0x80100000):
            return f"{cast}0x{v:08X}"
        if self.t.canon(pt) in ("char", "unsigned char", "signed char") and self.literal_ok(v):
            raw = self.read(v, 256)
            end = raw.find(b"\0")
            lit = _c_string(raw[:end]) if end >= 0 else None
            if lit is not None:
                self.literals.append((v, end + 1))
                return lit if pt == "char" else f"({pt} *){lit}"
        # inside an array the file declares, on an element boundary: &name[k]
        below = [(a2, h) for a2, hs in self.symbols.items() for h in hs
                 if h[1] == "data" and h[2] and a2 < v and h[4]]
        if below:
            a2, (name, _k, _arr, tstr, es, count) = max(below, key=lambda x: x[0])
            if (v - a2) % es == 0 and (count is None or (v - a2) // es < count) \
                    and not any(a2 < a3 <= v for a3 in self.symbols):
                ref = f"&{name}[{(v - a2) // es}]"
                return ref if pt in ("void", tstr) else f"{cast}{ref}"
        if self.extern_targets is not None and "(" not in pointee and self.is_data(v):
            # a pointer to data no name covers yet: named by its address, as an extern
            # the dump still defines (--extern-targets)
            name = f"D_{v:08X}"
            self.extern_targets[name] = "u8" if pt == "void" else pt
            return name
        raise DataInitSkip(f"pointer 0x{v:08X} names nothing this file declares")

    def render(self, ty, addr, size, indent=0, lead=0):
        k = ty[0]
        raw = self.read(addr, size)
        if k in ("int", "char"):
            n, signed = (1, True) if k == "char" else (ty[1], ty[2])
            v = int.from_bytes(raw[:n], "little")
            if self.load_field and n == 4 and v >= 0x80100000 and not VRAM_BASE <= v < self.img_end:
                return f"0x{v:08X}"           # a load destination: RAM no image's link names
            if n == 4 and 0x80010000 <= v < 0x80200000:
                raise DataInitSkip(f"an integer holds 0x{v:08X}, an address: type it as a pointer first")
            return self.num(v, n, signed)
        if k == "float":
            raise DataInitSkip("float")
        if k == "ptr":
            return self.ptr(ty[1], int.from_bytes(raw[:4], "little"))
        if k == "array":
            elem = ty[1]
            es, _ = self.t.layout(elem)
            count = size // es
            if elem[0] == "char" or (elem[0] == "int" and elem[1] == 1):
                body = raw[:count]
                nul = body.find(b"\0")
                text = body[:nul] if nul >= 0 else b""
                # a byte array that holds text: printable ASCII with letters in it
                # (a u8 table of small numbers never reads as a word)
                reads = elem[0] == "char" or self.textual or _reads_as_text(text)
                if nul >= 0 and not any(body[nul:]) and reads:
                    lit = _c_string(text, force=self.textual)
                    if lit is not None:
                        return lit
            if not any(raw):
                return "{ 0 }"
            if elem[0] in ("int", "char") and es < 4 and addr % 4 == 0:
                # words of small integers that read as addresses: a struct with
                # pointers in it, typed as a byte or halfword table
                for i in range(0, len(raw) - 3, 4):
                    w = int.from_bytes(raw[i:i + 4], "little")
                    if 0x80010000 <= w < 0x80200000 and w & 3 == 0:
                        raise DataInitSkip(f"a {es}-byte table holds 0x{w:08X}, an address: give it its struct type first")
            items = [self.render(elem, addr + i * es, es, indent + 4) for i in range(count)]
            return _wrap_list(items, indent, lead=lead)
        if k == "bitfield":
            raise DataInitSkip("bitfield")
        if k == "record":
            fs = self.t.fields(ty[1])
            if ty[1].get("tagUsed") == "union":
                fsz, _ = self.t.layout(fs[0][1])
                if fsz != size and any(raw[fsz:]):
                    raise DataInitSkip("union whose first member does not cover its bytes")
                fs = fs[:1]
            if not any(raw):
                return "{ 0 }"
            items, off = [], 0
            for _n, f in fs:
                if f[0] == "bitfield":
                    raise DataInitSkip("bitfield")
                fsz, fal = self.t.layout(f)
                start = (off + fal - 1) // fal * fal
                if any(raw[off:start]):
                    raise DataInitSkip("non-zero padding between fields")
                if fsz == 0:
                    raise DataInitSkip("flexible array member")
                # a load list's destination is a plain RAM address (the game's own calls
                # write them as numbers too: Cd_ReadFile_800112E4(6, 0x80154000))
                self.load_field = ty[1].get("name") == "LoadEntry" and _n == "dest"
                items.append(self.render(f, addr + start, fsz, indent + 4))
                self.load_field = False
                off = start + fsz
            if any(raw[off:]):
                raise DataInitSkip("non-zero padding after the last field")
            return _wrap_list(items, indent, lead=lead)
        raise DataInitSkip(f"cannot render {k}")


def _data_decls(files):
    """{name: [(path, decl-type text, array suffix, line text)]} for the `extern` declarations of D_ names."""
    out = {}
    for p in files:
        text = p.read_text(errors="replace")
        for m in RE_EXTERN_LINE.finditer(text):
            d = RE_DECLARATOR.match(m.group("decl").strip())
            if not d or "," in m.group("decl"):
                continue
            out.setdefault(d.group("name"), []).append(
                (p, d.group("type").strip(), d.group("arr"), m.group(0)))
    return out


def _dump_labels():
    """Every label address in the selected image's dump (functions, data, tables)."""
    out = set()
    for line in ASM_DUMP.read_text().splitlines():
        m = re.match(r"^(?:glabel|dlabel|jlabel|alabel)\s+\S*?_([0-9A-Fa-f]{8})\b", line)
        if m:
            out.add(int(m.group(1), 16))
    return out


def cmd_data_init(args):
    lines, funcs, total = parse_800()
    img_end = vram_of(FILE_BASE + total)
    bss_end = int(args.bss_end, 16) if args.bss_end else None
    code_spans = sorted((vram_of(f["start_off"]), vram_of(f["end_off"]), n) for n, f in funcs.items())
    code_starts = [c[0] for c in code_spans]
    read = _orig_reader()
    srcs = src_files()
    headers = sorted((ROOT / "include").glob("*.h"))
    decls = _data_decls(srcs + headers)
    # a header can declare another image's globals (the overlays share addresses):
    # only names this image's own files use
    mentioned = set()
    for p in srcs:
        mentioned |= set(re.findall(r"\bD_[0-9A-F]{8}\w*", p.read_text(errors="replace")))
    decls = {n: d for n, d in decls.items() if n in mentioned}
    defined = set()
    for p in srcs:
        for o in re.findall(r"^(?!extern)[A-Za-z_][^;(){}=]*\b(D_[0-9A-F]{8}\w*)\s*(?:\[[^\]]*\])*\s*[=;]",
                            p.read_text(errors="replace"), re.M):
            defined.add(o)
    # what C already defines (the last build's map), so an alias of it is left alone
    have = []
    # build.sh builds an image other than main into build/<key> unless $APE_BUILD says otherwise
    mp = (BUILD if IMAGE_KEY == "main" or "APE_BUILD" in os.environ else ROOT / "build" / IMAGE_KEY) \
        / "gen" / "map.json"
    if not mp.exists() and defined:
        sys.exit(f"data-init: {mp.relative_to(ROOT)} is missing: build the image first, so what C already "
                 "defines (and every alias inside it) is known")
    if mp.exists():
        # only objects the source still defines (the map may be older than the source)
        for k, v in json.loads(mp.read_text()).items():
            sec = re.search(r" data \.\w+\.(\S+)\)$", v["source"]) if k.startswith(("data_", "bss_")) else None
            if sec and (sec.group(1) in defined or re.match(r"L[0-9A-F]{8}$", sec.group(1))):
                have.append((v["vram"], v["vram"] + v["size"]))
    frozen = {ROOT / f for f in json.loads((ROOT / "tools" / "legacy_asm.json").read_text())}
    # where an array declared [] ends: the next label of the dump, or the next
    # name the image's sources use (declared or already defined)
    labels = sorted(_dump_labels() | {data_name_addr(n) for n in mentioned})
    jtbls = {int(a, 16) for a in re.findall(r"^dlabel jtbl_([0-9A-F]{8})", ASM_DUMP.read_text(), re.M)}
    want = set(args.names or ())
    owners = dict(o.split("=", 1) for o in (args.owner or ()))
    cands = []
    for name, ds in sorted(decls.items(), key=lambda kv: data_name_addr(kv[0]) or 0):
        a = data_name_addr(name)
        if want and name not in want or name in defined:
            continue
        in_file = VRAM_BASE <= a < img_end
        in_bss = bss_end is not None and img_end <= a < bss_end
        k = bisect.bisect_right(code_starts, a) - 1
        if in_file and k >= 0 and a < code_spans[k][1]:
            print(f"skip  {name}: is code (inside {code_spans[k][2]})")
            continue
        if not (in_file or in_bss):
            continue
        if any(s0 <= a < e0 for s0, e0 in have) or any(data_name_addr(n) == a for n in defined):
            continue                     # an alias of something C already defines
        reason = None
        if in_bss:
            # .bss has no dump labels to end an array declared [] -- a name above
            # one may be an element of it, so it is not given an object of its own
            below = max((data_name_addr(n) for n in decls if data_name_addr(n) < a), default=None)
            at_below = [d for n2, d2 in decls.items() if data_name_addr(n2) == below for d in d2
                        if d[0] not in frozen]
            if at_below and all(d[2].startswith("[]") for d in at_below):
                reason = f"may lie inside the array declared [] at 0x{below:08X}"
        local = [d for d in ds if d[0].suffix == ".c" and d[0] not in frozen]
        in_header = any(d[0].suffix == ".h" for d in ds)
        users = [p for p in srcs if p not in frozen
                 and re.search(r"\b" + re.escape(name) + r"\b", p.read_text(errors="replace"))]
        if name in owners:
            owner = ROOT / owners[name]
        elif not in_header and len({d[0] for d in local}) == 1:
            # a header-declared global's local `// Declared as` copy is one file's
            # view of it, not its owner: those are decided like any shared global
            owner = local[0][0]
        elif len(users) == 1:
            owner = users[0]
        else:
            # still sized (from a file that uses it), so what lies inside it stays alone
            owner = users[0] if users else None
            reason = reason or (f"declared in {', '.join(sorted({d[0].name for d in ds}))}, used by "
                                f"{len(users)} files; pass --owner {name}=<file>")
        if owner is None:
            print(f"skip  {name}: {reason}")
            continue
        cands.append((a, name, owner, ds, in_file, reason))
    asts = {}
    done, edits, extern_seen = [], {}, {}
    taken = []                     # (start, end) of objects defined this run
    blocked = []                   # (start, end) of objects left extern: their insides too
    for a, name, owner, ds, in_file, reason in cands:
        try:
            if owner not in asts:
                # the flags check-c parses every file with (some files do not
                # compile cleanly under clang's stricter rules)
                r = subprocess.run(["clang", "-target", "mipsel-unknown-none-elf", "-std=gnu89", "-fsyntax-only",
                                    "-Wno-everything", "-ferror-limit=0", "-nostdinc",
                                    "-I", str(ROOT / "include"), "-I", str(owner.parent),
                                    "-Xclang", "-ast-dump=json", str(owner)], capture_output=True, text=True)
                try:
                    asts[owner] = _CTypes(json.loads(r.stdout))
                except ValueError:
                    raise DataInitSkip(f"clang cannot parse {owner.name}")
            types = asts[owner]
            if not any(d[0] == owner for d in ds) and re.search(
                    r"^extern\b[^;]*\b" + re.escape(name) + r"\b", owner.read_text(), re.M):
                raise DataInitSkip(f"{owner.name} declares it in a form data-init does not rewrite "
                                   "(a function pointer); define it by hand")
            v = types.vars.get(name)
            if v is None:
                raise DataInitSkip(f"{owner.name} does not see a declaration")
            tstr = v["type"].get("desugaredQualType") or v["type"]["qualType"]
            ty = types.resolve(tstr)
            size, align = types.layout(ty)
            if a % align:
                raise DataInitSkip(f"address not {align}-aligned for its type")
            nxt = next((x for x in labels if x > a), img_end)
            if ty[0] == "array" and ty[2] is None:
                if not in_file:
                    raise DataInitSkip("array of unknown length in .bss")
                es, _ = types.layout(ty[1])
                raw = read(a, nxt - a)
                nul = raw.find(b"\0")
                text = raw[:nul] if nul >= 0 else b""
                textual = re.search(r"_str[A-Z0-9]", name) is not None
                if ty[1][0] == "char" or (ty[1][0] == "int" and ty[1][1] == 1 and (
                        textual and nul >= 0 or _reads_as_text(text))):
                    if nul < 0:
                        raise DataInitSkip("char array without a NUL before the next label")
                    size = nul + 1
                else:
                    size = (min(nxt, img_end) - a) // es * es
                if size == 0:
                    raise DataInitSkip("no bytes before the next label")
            if size == 0:
                raise DataInitSkip("zero-sized type")
            inside = next(((s0, e0) for s0, e0 in taken + blocked if s0 < a < e0), None)
            if inside:
                raise DataInitSkip(f"lies inside the object at 0x{inside[0]:08X} (an alias of part of it)")
            if reason and reason.startswith("may lie inside") and name in owners:
                reason = None             # an --owner says it is an object of its own
            if reason and reason.startswith("may lie inside"):
                # the array above it is itself an element of an object defined this run
                below = int(reason.rsplit("0x", 1)[1], 16)
                if any(s0 < below < e0 for s0, e0 in taken + have):
                    reason = None
            if reason:
                blocked.append((a, a + size))
                raise DataInitSkip(reason)
            ofuncs = unit_functions(owner)
            g8 = bool(ofuncs) and "-G8" in _cc_config_for(ofuncs[0], lines, funcs).split()
            if size <= 8 and g8 and _as_flags_for(ofuncs[0], lines, funcs) == "-G0":
                # cc1 -G8 puts a small definition in .sdata and the assembler then
                # reaches it through $gp, where the extern was a lui/%lo pair
                raise DataInitSkip("small data in a cc1 -G8 / assembler -G0 unit")
            if g8 and size <= 8 and any(d[2].startswith("[]") for d in ds):
                # small enough for .sdata, yet its users reach it through lui/%lo
                # because they see it without a size: the original defined it in
                # another file, and defining it in a user changes that user's code
                raise DataInitSkip("small data the code reaches without $gp: its defining file is not a user")
            end = a + size
            if in_file and end > img_end:
                raise DataInitSkip("runs past the end of the file")
            if any(a <= j < end for j in jtbls):
                raise DataInitSkip("covers a switch table")
            if any(s < end and a < e for s, e in taken):
                raise DataInitSkip("overlaps an object defined in this run (an alias inside it)")
            sym = {}
            for n2, v2 in types.vars.items():
                a2 = data_name_addr(n2)
                if a2 is not None:
                    t2 = v2["type"].get("desugaredQualType") or v2["type"]["qualType"]
                    t2 = re.sub(r"\b(const|volatile)\b", "", t2).strip()
                    arr = re.match(r"^([^\[]*?)\s*\[", t2)
                    es = count = None
                    try:
                        r2 = types.resolve(t2)
                        if r2[0] == "array":
                            es, count = types.layout(r2[1])[0], r2[2]
                    except DataInitSkip:
                        pass
                    sym.setdefault(a2, []).append((n2, "data", bool(arr), arr.group(1) if arr else t2,
                                                   es, count))
            for n2, f2 in types.funcs.items():
                a2 = addr_in_name(n2)
                if a2 is not None:
                    ft = [f["type"].get("desugaredQualType") or f["type"]["qualType"] for f in f2]
                    sym.setdefault(a2, []).insert(0, (n2, "func", False, ft, None, None))
            # a literal may go only where nothing else is: no name, no table, not this object
            lit_ok = lambda va: (VRAM_BASE <= va < img_end and va not in sym and not (a <= va < end)
                                 and not any(j == va for j in jtbls))
            # an array of a typedef'd function pointer: casts are written with the typedef's name
            sugared = re.sub(r"\b(const|volatile)\b", "", v["type"]["qualType"]).strip()
            m = re.match(r"^([A-Za-z_]\w*)\s*\[", sugared)
            sugar = {ty[1][1]: m.group(1)} if m and ty[0] == "array" and ty[1][0] == "ptr" else {}
            dr = _DataRenderer(types, read, sym, lit_ok, sugar, img_end)
            dr.textual = re.search(r"_str[A-Z0-9]", name) is not None
            if args.extern_targets:
                dr.extern_targets = {}
                dr.is_data = lambda va: (VRAM_BASE <= va < img_end and va not in sym and not (a <= va < end)
                                         and not (code_spans[bisect.bisect_right(code_starts, va) - 1][0] <= va
                                                  < code_spans[bisect.bisect_right(code_starts, va) - 1][1]))
            if in_file:
                lead = len(re.sub(r"^extern\s+", "", ds[0][1])) + len(name) + 8
                init = dr.render(ty, a, size, lead=lead)
            else:
                init = None
            for la, ln in dr.literals:
                if any(s < la + ln and la < e for s, e in taken):
                    raise DataInitSkip("a string it points at overlaps another object")
        except DataInitSkip as e:
            print(f"skip  {name}: {e}")
            continue
        taken.append((a, end))
        taken += [(la, la + ln) for la, ln in dr.literals]
        for en, et in sorted((dr.extern_targets or {}).items()):
            print(f"      extern {et} {en}[]")
        done.append((name, owner, size, in_file))
        local = [d for d in ds if d[0] == owner]
        if local:
            _p, ttext, arr, line = local[0]
        else:
            # the declaration the owner sees: its header's
            d0 = next((d for d in ds if d[0].suffix == ".h"), ds[0])
            ttext, arr, line = d0[1], d0[2], None
        sep = "" if ttext.endswith("*") else " "
        if init is None:
            defn = f"{ttext}{sep}{name}{arr};"
        else:
            if init == "{ 0 }" and arr.startswith("[]") and ty[0] == "array":
                arr = f"[{size // types.layout(ty[1])[0]}]" + arr[2:]   # all zero: { 0 } alone would size it 1
            defn = f"{ttext}{sep}{name}{arr} = {init};"
            ex_seen = extern_seen.setdefault(owner, set())
            for en, et in sorted((dr.extern_targets or {}).items()):
                if en not in ex_seen:
                    ex_seen.add(en)
                    defn = f"extern {et} {en}[];\n{defn}"
        edits.setdefault(owner, []).append((line, defn, name))
        print(f"ok    {name} ({size} bytes) -> {owner.relative_to(ROOT)}")
    print(f"data-init: {len(done)} definitions ({sum(s for _n, _o, s, f in done if f)} bytes initialised, "
          f"{sum(s for _n, _o, s, f in done if not f)} bytes .bss) in {len(edits)} files")
    if not args.write:
        return
    blank = lambda m: re.sub(r"[^\n]", " ", m.group(0))

    def clang_errors(path):
        r = subprocess.run(["clang", "-target", "mipsel-unknown-none-elf", "-std=gnu89", "-fsyntax-only",
                            "-Wno-everything", "-ferror-limit=0", "-nostdinc", "-I", str(ROOT / "include"),
                            "-I", str(path.parent), str(path)], capture_output=True, text=True)
        return [ln for ln in r.stderr.splitlines() if ": error:" in ln]

    for owner, es in edits.items():
        before = len(clang_errors(owner))
        text = owner.read_text()
        new_defs, late = [], []
        for line, defn, name in es:
            # every name the initialiser uses must be declared above it: one
            # declared further down the file keeps the extern where it is and
            # puts the definition before the first function after that point
            bare = _C_SKIP_RE.sub(blank, text)
            at = text.find(line) if line is not None else -1
            need = 0
            for ident in set(re.findall(r"\b[A-Za-z_]\w*_[0-9A-F]{8}\w*\b", defn)) - {name}:
                m = re.search(r"\b" + re.escape(ident) + r"\b", bare)
                if m:
                    need = max(need, m.end())
            if line is not None and at >= 0 and need <= at:
                m = RE_EXTERN_LINE.search(line)
                cmt = m.group("cmt") if m else None
                rep = (cmt + "\n" + defn) if cmt else defn
                text = text.replace(line, rep, 1)
            elif need:
                late.append((need, defn))
            else:
                new_defs.append(defn)
        for need, defn in sorted(late, reverse=True):
            spans = [d for d in _c_function_spans(text) if d["start"] >= need]
            at = spans[0]["start"] if spans else len(text)
            while True:
                prev = text.rfind("\n", 0, max(at - 1, 0))
                if prev >= 0 and text[prev + 1:at].lstrip().startswith("//"):
                    at = prev + 1
                    continue
                break
            text = text[:at] + defn + "\n\n" + text[at:]
        if new_defs:
            shared = "// Data other files use too (declared in their headers), defined in the file that owns it.\n"
            spans = _c_function_spans(text)
            first = spans[0]["start"] if spans else len(text)
            mark = next((m for m in (shared, DATA_BLOCK_OLD, DATA_BLOCK_NEW) if 0 <= text.find(m) < first), None)
            if mark is not None:
                # after the file's data block (or into the shared block a
                # previous run started), which ends at its first blank line
                end = text.find("\n\n", text.find(mark))
                at = end + 1 if 0 <= end < first else first
                block = ("" if mark == shared else "\n" + shared) + "\n".join(new_defs) + "\n"
            else:
                at = first
                # back up over the comment lines that introduce the first function
                while True:
                    prev = text.rfind("\n", 0, max(at - 1, 0))
                    if prev >= 0 and text[prev + 1:at].lstrip().startswith("//"):
                        at = prev + 1
                        continue
                    break
                block = shared + "\n".join(new_defs) + "\n\n"
            text = text[:at] + block + text[at:]
        text = text.replace(DATA_BLOCK_OLD, DATA_BLOCK_NEW)
        owner.write_text(text)
        after = clang_errors(owner)
        if len(after) > before:
            print(f"data-init: clang reports {len(after) - before} new error(s) in {owner.relative_to(ROOT)}:\n"
                  + "\n".join(after[:10]))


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

    p = sub.add_parser("units")
    p.set_defaults(fn=cmd_units)

    p = sub.add_parser("gen-link")
    p.add_argument("units", nargs="*",
                   help="compiled C units (.mas.s). An image with no C matches "
                        "yet links entirely from asm, so this may be empty")
    p.set_defaults(fn=cmd_gen_link)

    p = sub.add_parser("check-c")
    p.add_argument("--all-images", action="store_true",
                   help="check every production C source instead of the selected image")
    p.set_defaults(fn=cmd_check_c)

    p = sub.add_parser("check-data")
    p.add_argument("--all-images", action="store_true",
                   help="check every image's build (build/, build/<key>/) instead of the selected image's")
    p.set_defaults(fn=cmd_check_data)

    p = sub.add_parser("gen-undefined")
    p.set_defaults(fn=cmd_gen_undefined)

    p = sub.add_parser("report-diff")
    p.add_argument("built")
    p.add_argument("orig")
    p.add_argument("map")
    p.set_defaults(fn=cmd_report_diff)

    p = sub.add_parser("image-hashes")
    p.add_argument("--write", action="store_true",
                   help="regenerate tools/image_hashes.json from orig/ and the disc dump")
    p.set_defaults(fn=cmd_image_hashes)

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

    p = sub.add_parser("progress")
    p.add_argument("--out", default=str(ROOT / "docs" / "images" / "progress.svg"))
    p.set_defaults(fn=cmd_progress)

    p = sub.add_parser("verified")
    p.add_argument("--out", default=str(ROOT / "docs" / "images" / "verified.svg"))
    p.set_defaults(fn=cmd_verified)

    p = sub.add_parser("field-uses")
    p.set_defaults(fn=cmd_field_uses)

    p = sub.add_parser("data-init")
    p.add_argument("names", nargs="*", help="only these D_ globals (default: every extern one in the image)")
    p.add_argument("--owner", action="append", metavar="NAME=FILE",
                   help="the src/ file that defines a global several files use")
    p.add_argument("--extern-targets", action="store_true",
                   help="a pointer to data no name covers becomes an extern D_<ADDR>[] the dump keeps defining")
    p.add_argument("--bss-end", metavar="ADDR",
                   help="also define uninitialised globals from the end of the file up to ADDR (hex)")
    p.add_argument("--write", action="store_true", help="edit the files (default: report only)")
    p.set_defaults(fn=cmd_data_init)

    p = sub.add_parser("build-disc")
    p.set_defaults(fn=cmd_build_disc)

    args = ap.parse_args()
    # $APE_IMAGE selects which code image every geometry-reading subcommand
    # works on, the same way $APE_BUILD moves the build tree. build.sh exports
    # it; a command given an explicit --image works on that image instead.
    # The commands that run before asm/ has been generated (a fresh checkout
    # has no dumps) never select an image: selecting one needs its dump.
    if args.cmd in ("image-vars", "image-keys", "extract-disc", "asm-sync", "asm-regen", "asm-layout",
                    "image-hashes"):
        pass
    elif (getattr(args, "image", None) is None
            or args.cmd not in ("psyq-match", "disasm", "bns-carve")):
        select_image(os.environ.get("APE_IMAGE", "main"))
    args.fn(args)


if __name__ == "__main__":
    main()
