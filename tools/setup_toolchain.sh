#!/bin/bash
# One-time toolchain install for the Ape Escape decomp. Installs everything under
# $APE_TOOLS (default ~/ape-tools); nothing needs sudo, brew, or a VM.
#
#   gcc-2.8.1-psx   pinned compiler (decompals/old-gcc release 0.17, native binaries)
#   gcc-2.7.2-psx   kept for reference/bisecting; the build no longer uses it
#   binutils-mips   GNU as/ld 2.42 built from source for target mips-linux-gnu
#   maspsx          ASPSX-compatible assembler shim (needs python >= 3.10, via uv)
#   gdb-mips        cross gdb for mipsel-none-elf, for APE_DEBUG=1 source debugging
set -euo pipefail
APE_TOOLS="${APE_TOOLS:-$HOME/ape-tools}"
mkdir -p "$APE_TOOLS"
cd "$APE_TOOLS"

OLD_GCC_TAG=0.17
BINUTILS_VER=2.42
MASPSX_COMMIT=42b862c988fe7a13fe4e7ac0ebec90ed6b9fb763
GDB_VER=12.1
GMP_VER=6.3.0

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

# --- cross gdb (only the APE_DEBUG=1 debug build needs it) ---
# Pinned at 12.1 because it reads the stabs these compilers emit, which is where
# the types and locals live. macOS ships no MIPS gdb and there is no brew here,
# so it is built from source -- along with GMP, a hard requirement since gdb 12.
if [ ! -x gdb-mips/bin/mipsel-none-elf-gdb ]; then
    JOBS="$(sysctl -n hw.ncpu 2>/dev/null || nproc)"
    mkdir -p src && cd src
    if [ ! -f "$APE_TOOLS/gmp/lib/libgmp.a" ]; then
        echo "== building gmp $GMP_VER =="
        [ -f "gmp-$GMP_VER.tar.xz" ] || curl -sL -O "https://ftp.gnu.org/gnu/gmp/gmp-$GMP_VER.tar.xz"
        tar xf "gmp-$GMP_VER.tar.xz"
        rm -rf build-gmp && mkdir build-gmp && cd build-gmp
        "../gmp-$GMP_VER/configure" --prefix="$APE_TOOLS/gmp" --disable-shared \
            > configure.log 2>&1
        make -j"$JOBS" > build.log 2>&1
        make install > install.log 2>&1
        cd ..
    fi
    echo "== building gdb $GDB_VER for mipsel-none-elf (takes a few minutes) =="
    [ -f "gdb-$GDB_VER.tar.xz" ] || curl -sL -O "https://ftp.gnu.org/gnu/gdb/gdb-$GDB_VER.tar.xz"
    rm -rf "gdb-$GDB_VER" && tar xf "gdb-$GDB_VER.tar.xz"
    # gdb 12.1 predates clang 16, which rejects `T (-1) < T (0)` as a non-constant
    # expression when -1 falls outside the enum's range; ask the underlying type
    # about its signedness instead (the fix upstream settled on)
    perl -0pi -e 's/integer_for_size<sizeof \(T\), static_cast<bool>\(T \(-1\) < T \(0\)\)>::type/integer_for_size<sizeof (T), std::is_signed<typename std::underlying_type<T>::type>::value>::type/' \
        "gdb-$GDB_VER/gdbsupport/enum-flags.h"
    rm -rf build-gdb && mkdir build-gdb && cd build-gdb
    # MAKEINFO=true: no makeinfo here, and the .info manuals are not wanted
    "../gdb-$GDB_VER/configure" --target=mipsel-none-elf \
        --prefix="$APE_TOOLS/gdb-mips" --with-libgmp-prefix="$APE_TOOLS/gmp" \
        --disable-nls --disable-werror --disable-sim --disable-binutils \
        --disable-ld --disable-gas --disable-gold --disable-gprof \
        --disable-gdbserver --without-python --with-system-zlib > configure.log 2>&1
    make all-gdb MAKEINFO=true -j"$JOBS" > build.log 2>&1
    make install-gdb MAKEINFO=true > install.log 2>&1
    cd "$APE_TOOLS" && rm -rf src/build-gdb src/build-gmp "src/gdb-$GDB_VER" "src/gmp-$GMP_VER"
fi

echo "toolchain ready in $APE_TOOLS"
