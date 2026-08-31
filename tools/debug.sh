#!/bin/bash
# Source-level debugging: PCSX-Redux's GDB server + the full-symbol debug build.
#
# Usage:  APE_DEBUG=1 bash build.sh     # once -- produces build/debug/
#         bash tools/debug.sh [disc.cue]
#         bash tools/debug.sh --server [disc.cue]  # start Redux for VS Code
#
# Boots the disc in PCSX-Redux and attaches gdb to it with build/debug's symbols,
# leaving you at a gdb prompt inside the running game. `break func_8004AA44`,
# `bt`, `next`, `info locals`, `ptype p` all work in matched functions -- see the
# Source-level debugging section of README.md. Quit gdb with `quit`; the
# emulator keeps running, so you can re-attach without rebooting the game.
# `--server` stops after starting Redux, letting VS Code's cppdbg attach instead.
#
# The debug ELF describes the *retail* executable byte for byte, so it is just
# as valid against an original disc as against build/Recomp Ape Escape (Europe).
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."

SERVER_ONLY=0
case "${1:-}" in
    --server) SERVER_ONLY=1; shift ;;
    --help|-h)
        sed -n '1,13p' "$0"
        exit 0
        ;;
esac

APE_TOOLS="${APE_TOOLS:-$HOME/ape-tools}"
GDB="${GDB:-$APE_TOOLS/gdb-mips/bin/mipsel-none-elf-gdb}"
REDUX="${REDUX:-/Applications/PCSX-Redux.app}"
PORT="${PORT:-3333}"
ELF="build/debug/ape-debug.elf"
DISC="${1:-Ape Escape (Europe)/Ape Escape (Europe).cue}"

[ -f "$ELF" ] || { echo "error: $ELF missing -- run: APE_DEBUG=1 bash build.sh" >&2; exit 1; }
[ -x "$GDB" ] || { echo "error: no MIPS gdb at $GDB" >&2
                   echo "run: bash tools/setup_toolchain.sh" >&2; exit 1; }
[ -d "$REDUX" ] || { echo "error: PCSX-Redux not found at $REDUX" >&2; exit 1; }
[ -f "$DISC" ] || { echo "error: no disc image at $DISC" >&2; exit 1; }

if ! nc -z localhost "$PORT" 2>/dev/null; then
    # Four things here are not optional. `open -a` rather than running the
    # binary: launched straight from a shell with no window server the app dies
    # in ImGui's monitor-list assert. -interpreter: the dynarec does not serve
    # GDB breakpoints (they simply never fire). -exec: nothing on Redux's command
    # line boots the disc, and until the CPU is actually executing its GDB stub
    # answers every packet with "timeout", which gdb reports as `Remote replied
    # unexpectedly`. -no-trace: Redux's instruction tracer is persisted in
    # ~/.config/pcsx-redux/pcsx.json, and leaving it on costs everything --
    # measured, the game does not advance at all and burns a full core, against
    # full PAL speed at ~60% of one core with it off.
    echo "== starting PCSX-Redux on $DISC =="
    open -a "$REDUX" --args -interpreter -no-trace -debugger -gdb-port "$PORT" \
        -loadiso "$PWD/$DISC" -exec "PCSX.resumeEmulator()"
    for _ in $(seq 30); do
        nc -z localhost "$PORT" 2>/dev/null && break
        sleep 1
    done
    nc -z localhost "$PORT" 2>/dev/null || {
        echo "error: PCSX-Redux did not open GDB port $PORT" >&2
        exit 1
    }
    sleep 3        # let the BIOS hand over to the game before gdb interrupts it
fi

[ "$SERVER_ONLY" = "1" ] && exit 0

# mips:3000 explicitly: the ELF says mips:4000 and gdb warns about the mismatch
exec "$GDB" -q "$ELF" \
    -ex "set confirm off" \
    -ex "set pagination off" \
    -ex "set architecture mips:3000" \
    -ex "set directories $PWD" \
    -ex "target remote localhost:$PORT"
