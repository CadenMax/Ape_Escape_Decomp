#!/bin/bash
# Build SCES_015.64 from asm/ + src/ and verify it is byte-identical to the original.
#
# Usage:  bash build.sh
# Output: build/SCES_015.64  (+ MATCH/MISMATCH verdict; nonzero exit on mismatch)
#
# PINNED toolchains (verified byte-identical), installed by tools/setup_toolchain.sh.
# The EXE carries two codegen camps and each needs its own compiler; `ape.py
# cc-config` picks per function from the target asm (see its comment):
#   GCC 2.7.2 PSX  -O2 -G8  |  maspsx --aspsx-version=2.79 | fix-delay-slots | as
#   GCC 2.8.1 PSX  -O2 -G0  |  ape.py expand-macros                          | as
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")"

# --- toolchain locations ($APE_TOOLS, default ~/ape-tools) ---
APE_TOOLS="${APE_TOOLS:-$HOME/ape-tools}"
AS="$APE_TOOLS/binutils-mips/bin/mips-linux-gnu-as"
LD="$APE_TOOLS/binutils-mips/bin/mips-linux-gnu-ld"
OBJCOPY="$APE_TOOLS/binutils-mips/bin/mips-linux-gnu-objcopy"
NM="$APE_TOOLS/binutils-mips/bin/mips-linux-gnu-nm"
UV="${UV:-$HOME/.local/bin/uv}"
PY312="$("$UV" python find 3.12 2>/dev/null || true)"   # maspsx needs python >= 3.10
MASPSX="$APE_TOOLS/maspsx/maspsx.py"
for tool in "$APE_TOOLS/gcc-2.7.2-psx/cc1" "$APE_TOOLS/gcc-2.8.1-psx/cc1" \
            "$AS" "$LD" "$OBJCOPY" "$NM" "$UV" "$PY312" "$MASPSX"; do
    [ -e "$tool" ] || { echo "error: missing toolchain component: $tool" >&2
                        echo "run: bash tools/setup_toolchain.sh" >&2; exit 1; }
done

APE="python3 tools/ape.py"

# --- optional debug build: APE_DEBUG=1 bash build.sh ---
# Adds DWARF line info to build/ape.elf for source-level breakpoints in a GDB
# server (PCSX-Redux). The flat SCES_015.64 must still come out byte-identical:
# -g only adds directives, and the debug sections are non-alloc so objcopy drops
# them. Step 6 verifies that rather than assuming it. Two changes are needed:
#   * cpp WITHOUT -P, so its line markers survive and .loc points at src/*.c
#     instead of at line numbers in the preprocessed .i
#   * cc1 -g, then strip the COFF-only records the ELF assembler rejects
APE_DEBUG="${APE_DEBUG:-0}"
if [ "$APE_DEBUG" = "1" ]; then
    CPPFLAGS=()            # keep '# line' markers
    CC1_DEBUG=(-g)
    echo "== debug build: DWARF line info -> build/ape.elf =="
else
    CPPFLAGS=(-P)
    CC1_DEBUG=()
fi

ORIG="orig/SCES_015.64"
if [ ! -f "$ORIG" ]; then
    echo "== extracting original EXE from disc image =="
    $APE extract-disc "Ape Escape (Europe)/Ape Escape (Europe).bin" orig
fi

rm -rf build/gen build/obj
mkdir -p build/gen build/obj

# 1. C -> asm with the per-function pipeline (one function per file -- see README).
# cc-config is read once (it parses 800.s) into a lookup file; bash 3.2 on macOS
# has no associative arrays, so build.sh looks each unit up with awk.
$APE cc-config > build/gen/ccconfig.txt
UNITS=()
for src in src/*.c; do
    base="$(basename "$src" .c)"
    # set -- splits the config into $1=version, $2..=flags (see mizuchi.yaml)
    set -- $(awk -v b="$base" '$1==b {print; exit}' build/gen/ccconfig.txt)
    [ $# -ge 3 ] || { echo "error: no compiler config for $base" >&2; exit 1; }
    shift; ver="$1"; shift
    "$APE_TOOLS/gcc-$ver-psx/cpp" ${CPPFLAGS[@]+"${CPPFLAGS[@]}"} -undef -nostdinc \
        -I include "$src" -o "build/gen/$base.i"
    "$APE_TOOLS/gcc-$ver-psx/cc1" "$@" ${CC1_DEBUG[@]+"${CC1_DEBUG[@]}"} -quiet \
        "build/gen/$base.i" -o "build/gen/$base.cc1.s"
    if [ "$ver" = "2.8.1" ]; then
        $APE expand-macros < "build/gen/$base.cc1.s" > "build/gen/$base.mas.s"
    else
        "$PY312" "$MASPSX" --aspsx-version=2.79 "build/gen/$base.cc1.s" \
            | $APE fix-delay-slots > "build/gen/$base.mas.s"
    fi
    # COFF type records only appear with -g and only survive the 2.8.1 path
    # (maspsx drops them itself); the ELF assembler cannot parse them
    if [ "$APE_DEBUG" = "1" ]; then
        $APE strip-coff-debug < "build/gen/$base.mas.s" > "build/gen/$base.dbg.s"
        mv "build/gen/$base.dbg.s" "build/gen/$base.mas.s"
    fi
    UNITS+=("build/gen/$base.mas.s")
done

# 2. generate split asm + linker script (drops C-matched functions from 800.s)
$APE gen-link "${UNITS[@]}"

# 3. assemble
"$AS" -EL -march=r3000 -G0 -I include -o build/obj/header.o asm/header.s
# the dump contains data disassembled as MIPS III-looking instructions, so it
# needs a laxer -march and warnings silenced; the final hash verifies every byte
"$AS" -EL -march=mips3 -G0 -W -I include -o build/obj/800_split.o build/gen/800_split.s
# Psy-Q library modules relinked from the SDK's own objects (gen-link emits
# this only when tools/psyq_link.json and the SDK libs are present)
if [ -f build/gen/psyq_split.s ]; then
    "$AS" -EL -march=r3000 -G0 -I include -o build/obj/psyq_split.o build/gen/psyq_split.s
fi
for src in src/*.c; do
    base="$(basename "$src" .c)"
    "$AS" -EL -march=r3000 -G0 -I include -o "build/obj/$base.o" "build/gen/${base}_split.s"
done

# 4. link + flatten to PS-EXE (out-of-image references are synthesized from
# their address-encoding names: hardware regs, overlays, junk jal targets)
"$NM" build/obj/*.o | $APE gen-undefined > build/gen/undefined.ld
"$LD" -EL -T build/gen/link.ld --entry=0x800A3740 -o build/ape.elf
"$OBJCOPY" -O binary build/ape.elf build/SCES_015.64
# the debug ELF gets its own name: both modes link to build/ape.elf, so without
# this an ordinary `bash build.sh` silently throws the debug symbols away
if [ "$APE_DEBUG" = "1" ]; then
    cp build/ape.elf build/ape-debug.elf
fi

# 5. regenerate Mizuchi pipeline inputs (asm/funcs, build/funcs target objects,
# build/mizuchi.map) -- incremental, only reassembles what changed
$APE mizuchi-prep --as "$AS"

# 6. verify
$APE report-diff build/SCES_015.64 "$ORIG" build/gen/map.json

# 7. refresh the README progress grid -- main checkout only: mizuchi worktrees
# commit with `git add -A`, and per-branch grid deltas would collide on merge
if [ "$(git rev-parse --git-dir 2>/dev/null)" = ".git" ]; then
    $APE progress
fi
