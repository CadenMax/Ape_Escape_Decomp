#!/bin/bash
# One-time toolchain install for the Ape Escape decomp. Installs everything under
# $APE_TOOLS (default ~/ape-tools); nothing needs sudo, brew, or a VM.
#
#   gcc-2.8.1-psx   pinned compiler (decompals/old-gcc release 0.17, native binaries)
#   gcc-2.7.2-psx   kept for reference/bisecting; the build no longer uses it
#   binutils-mips   GNU as/ld 2.42 built from source for target mips-linux-gnu
#   maspsx          ASPSX-compatible assembler shim (needs python >= 3.10, via uv)
set -euo pipefail
APE_TOOLS="${APE_TOOLS:-$HOME/ape-tools}"
mkdir -p "$APE_TOOLS"
cd "$APE_TOOLS"

OLD_GCC_TAG=0.17
BINUTILS_VER=2.42
MASPSX_COMMIT=42b862c988fe7a13fe4e7ac0ebec90ed6b9fb763

# --- GCC PSX (cc1 + cpp): 2.8.1 builds the game, 2.7.2 stays for comparison ---
for ver in 2.8.1 2.7.2; do
    [ -x "gcc-$ver-psx/cc1" ] && continue
    case "$(uname -s)" in
        Darwin) ASSET="gcc-$ver-psx-macos.tar.gz" ;;
        *)      ASSET="gcc-$ver-psx.tar.gz" ;;
    esac
    echo "== downloading $ASSET (decompals/old-gcc $OLD_GCC_TAG) =="
    mkdir -p "gcc-$ver-psx" && cd "gcc-$ver-psx"
    curl -sL "https://github.com/decompals/old-gcc/releases/download/$OLD_GCC_TAG/$ASSET" | tar xz
    cd ..
done

# --- MIPS binutils (as, ld, nm, objcopy, objdump, readelf) ---
if [ ! -x binutils-mips/bin/mips-linux-gnu-as ]; then
    echo "== building binutils $BINUTILS_VER for mips-linux-gnu (takes a few minutes) =="
    mkdir -p src && cd src
    [ -f "binutils-$BINUTILS_VER.tar.xz" ] || \
        curl -sL -O "https://ftp.gnu.org/gnu/binutils/binutils-$BINUTILS_VER.tar.xz"
    tar xf "binutils-$BINUTILS_VER.tar.xz"
    rm -rf build-binutils && mkdir build-binutils && cd build-binutils
    # --with-system-zlib: the bundled zlib does not compile against modern macOS SDKs
    "../binutils-$BINUTILS_VER/configure" --target=mips-linux-gnu \
        --prefix="$APE_TOOLS/binutils-mips" --with-system-zlib --disable-werror \
        --disable-gdb --disable-gdbserver --disable-gprofng --disable-nls \
        MAKEINFO=true > configure.log 2>&1
    make -j"$(sysctl -n hw.ncpu 2>/dev/null || nproc)" MAKEINFO=true > build.log 2>&1
    make install MAKEINFO=true > install.log 2>&1
    cd "$APE_TOOLS" && rm -rf src/build-binutils "src/binutils-$BINUTILS_VER"
fi

# --- maspsx (pinned commit) ---
if [ ! -f maspsx/maspsx.py ]; then
    echo "== cloning maspsx @ $MASPSX_COMMIT =="
    git clone -q https://github.com/mkst/maspsx.git
    git -C maspsx checkout -q "$MASPSX_COMMIT"
fi

# --- uv + python 3.12 for maspsx ---
if [ ! -x "$HOME/.local/bin/uv" ]; then
    echo "== installing uv (user-space) =="
    curl -LsSf https://astral.sh/uv/install.sh | sh -s -- -q
fi
"$HOME/.local/bin/uv" python install 3.12 -q

echo "toolchain ready in $APE_TOOLS"
