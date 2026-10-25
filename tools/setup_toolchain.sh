#!/bin/bash
# One-time toolchain install for the Ape Escape decomp. Installs everything under
# $APE_TOOLS (default ~/ape-tools); nothing needs sudo, brew, or a VM.
#
#   gcc-2.8.1-psx   pinned compiler (decompals/old-gcc release 0.17, native binaries)
#   gcc-2.7.2-psx   pinned compiler for remaining older-codegen units
#   binutils-mips   GNU as/ld 2.42 built from source for target mips-linux-gnu
#   maspsx          ASPSX-compatible assembler shim (needs python >= 3.10, via uv)
#   spimdisasm      disassembler that turns the disc's code into asm/ on the first build (pinned, in a venv)
#   gdb-mips        cross gdb for mipsel-none-elf, for APE_DEBUG=1 source debugging
#   win32emu        runs 32-bit Windows console tools on Unicorn (tools/win32emu/win32emu.py)
#   psyq-orig/4.1   Sony's original PsyQ 4.1 CC1PSX.EXE (24 MINI3 functions are pinned to it),
#                   fetched from decomp.me's public compiler image, checked by SHA-1
set -euo pipefail
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
APE_TOOLS="${APE_TOOLS:-$HOME/ape-tools}"
mkdir -p "$APE_TOOLS"
cd "$APE_TOOLS"

OLD_GCC_TAG=0.17
BINUTILS_VER=2.42
MASPSX_COMMIT=42b862c988fe7a13fe4e7ac0ebec90ed6b9fb763
GDB_VER=12.1
GMP_VER=6.3.0
SPIMDISASM_VER=1.42.2
RABBITIZER_VER=1.16.2
PSYQ41_SHA1=866836bdfd1752ccbd07405ebaa904fc92ebc0c1

# the host tools the source builds below need; say which is missing up front,
# since a failing configure only writes its reason to a log
missing=""
for t in git curl python3 make cc c++ m4 xz tar perl; do
    command -v "$t" >/dev/null 2>&1 || missing="$missing $t"
done
if [ -n "$missing" ]; then
    echo "error: missing host tools:$missing (see the README's 'Install the basics')" >&2
    exit 1
fi
# decompals/old-gcc ships the old compilers for macOS and, on Linux, as static
# 32-bit x86 (i386) binaries: any x86-64 Linux runs them, an ARM one needs i386
# emulation (Rosetta only translates x86-64, so it is not enough)
case "$(uname -s)/$(uname -m)" in
    Linux/x86_64|Linux/i?86|Darwin/*) ;;
    Linux/*)
        if ! ls /proc/sys/fs/binfmt_misc 2>/dev/null | grep -q 'qemu-i386'; then
            echo "error: the PSX compilers are 32-bit x86 Linux binaries and this is $(uname -m) Linux;" >&2
            echo "       install i386 emulation first (Debian/Ubuntu: sudo apt install qemu-user-static)" >&2
            exit 1
        fi ;;
esac

# --- GCC PSX (cc1 + cpp): both versions are selected by audited assignments ---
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

# --- spimdisasm (pinned): build.sh's first run disassembles the disc into asm/ with it ---
if [ ! -x spimdisasm-venv/bin/singleFileDisasm ]; then
    echo "== installing spimdisasm $SPIMDISASM_VER =="
    "$HOME/.local/bin/uv" venv -q --python 3.12 spimdisasm-venv
    "$HOME/.local/bin/uv" pip install -q --python spimdisasm-venv/bin/python \
        "spimdisasm==$SPIMDISASM_VER" "rabbitizer==$RABBITIZER_VER"
fi

# --- win32emu + the original PsyQ 4.1 compiler (MINI3's pinned functions) ---
# Sony's CC1PSX.EXE is not ours to ship: it comes from the image decomp.me itself downloads
# (ghcr.io/decompme/compilers/ps1/psyq4.1), and is checked against the copy every MINI3 match was made with.
if [ ! -x win32emu/win32emu ]; then
    echo "== setting up win32emu (unicorn + pefile) =="
    mkdir -p win32emu
    "$HOME/.local/bin/uv" venv -q --python 3.12 win32emu/venv
    "$HOME/.local/bin/uv" pip install -q --python win32emu/venv/bin/python unicorn==2.1.4 pefile==2024.8.26
    cat > win32emu/win32emu <<'SH'
#!/bin/bash
# Run a 32-bit Windows console tool (Unicorn x86 emulation + Python KERNEL32): win32emu TOOL.EXE args...
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec "$here/venv/bin/python" "$here/win32emu.py" "$@"
SH
    chmod +x win32emu/win32emu
fi
cp "$REPO/tools/win32emu/win32emu.py" win32emu/win32emu.py
if [ ! -f psyq-orig/4.1/CC1PSX.EXE ]; then
    echo "== downloading PsyQ 4.1 CC1PSX.EXE (decomp.me compiler image) =="
    mkdir -p psyq-orig/4.1 && tmp="$(mktemp -d)"
    reg=https://ghcr.io/v2/decompme/compilers/ps1/psyq4.1
    tok="$(curl -s "https://ghcr.io/token?scope=repository:decompme/compilers/ps1/psyq4.1:pull" | python3 -c 'import sys, json; print(json.load(sys.stdin)["token"])')"
    hdr=(-H "Authorization: Bearer $tok" -H "Accept: application/vnd.oci.image.index.v1+json, application/vnd.oci.image.manifest.v1+json")
    man="$(curl -s "${hdr[@]}" "$reg/manifests/latest" | python3 -c 'import sys, json
m = json.load(sys.stdin)
print(next(x["digest"] for x in m["manifests"] if x["platform"]["os"] == "linux"))')"
    for layer in $(curl -s "${hdr[@]}" "$reg/manifests/$man" | python3 -c 'import sys, json; [print(l["digest"]) for l in json.load(sys.stdin)["layers"]]'); do
        curl -sL "${hdr[@]}" "$reg/blobs/$layer" | tar xz -C "$tmp"
    done
    cp "$tmp/compilers/ps1/psyq4.1/CC1PSX.EXE" psyq-orig/4.1/CC1PSX.EXE && rm -rf "$tmp"
    if [ "$(python3 -c "import hashlib, sys; print(hashlib.sha1(open(sys.argv[1], 'rb').read()).hexdigest())" psyq-orig/4.1/CC1PSX.EXE)" != "$PSYQ41_SHA1" ]; then
        echo "PsyQ 4.1 CC1PSX.EXE does not match $PSYQ41_SHA1; MINI3 would not build byte-identical" >&2
        rm -f psyq-orig/4.1/CC1PSX.EXE; exit 1
    fi
fi
cat > psyq-orig/4.1/cc1 <<'SH'
#!/bin/bash
# Original PsyQ CC1PSX.EXE of this directory, run through win32emu (no Rosetta).
# Same calling convention as the native cc1 wrappers: cc1 [flags] -quiet in.i -o out.s
# Output keeps the CRT's CRLF line ends, exactly as under Wibo.
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec "$here/../../win32emu/win32emu" "$here/CC1PSX.EXE" "$@"
SH
chmod +x psyq-orig/4.1/cc1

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
