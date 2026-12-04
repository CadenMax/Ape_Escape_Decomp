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
#   win32emu        runs 32-bit Windows console tools on Unicorn (tools/toolchain/win32emu.py)
#   psyq-orig/4.1   Sony's original PsyQ 4.1 CC1PSX.EXE (24 MINI3 functions are pinned to it),
#                   fetched from decomp.me's public compiler image
#
# Every download is pinned to an exact version and checked before use: tarballs
# and release assets by the SHA-256 below, the maspsx clone by its commit, the
# Python packages by tools/toolchain/requirements-*.txt (uv --require-hashes), the PsyQ
# image by its manifest digest, layer digest and the compiler's own hashes.
# A mismatch stops the install and names the file.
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
UV_VER=0.11.28
PYTHON_VER=3.12.13
PSYQ41_MANIFEST=sha256:3c6fa6abbe8f47ef669875e97da1a6bcfd76f2a4beb2d96b8e5f49d1d29abbf1   # linux/amd64
PSYQ41_SHA1=866836bdfd1752ccbd07405ebaa904fc92ebc0c1
PSYQ41_SHA256=17b0d9dc6a80b2aaec90f912bb442321ec8bc5cecaf7071f5bd187e1d6525d49

# SHA-256 of every file this script downloads
sha256_of() {
    case "$1" in
        gcc-2.8.1-psx-macos.tar.gz)        echo bab0c6ea1f394573d5aabbdd7b37e36aceeb83c522141d946a87a9f58c199ea0 ;;
        gcc-2.8.1-psx.tar.gz)              echo f6f6e883942d4d3289d048236c672e71ed410e546aaae8ff655952f1567e1be0 ;;
        gcc-2.7.2-psx-macos.tar.gz)        echo 4280894661c9792bc19f5c970c283d35381937fb44e479a91d0c044c95fcd208 ;;
        gcc-2.7.2-psx.tar.gz)              echo 500a459b3485e885a8d302cac23c2a4632f3900e03a09153f6190699fd723571 ;;
        binutils-2.42.tar.xz)              echo f6e4d41fd5fc778b06b7891457b3620da5ecea1006c6a4a41ae998109f85a800 ;;
        gmp-6.3.0.tar.xz)                  echo a3c2b80201b89e68616f4ad30bc66aee4927c3ce50e33929ca819d5c43538898 ;;
        gdb-12.1.tar.xz)                   echo 0e1793bf8f2b54d53f46dea84ccfd446f48f81b297b28c4f7fc017b818d69fed ;;
        uv-aarch64-apple-darwin.tar.gz)    echo 33540eb7c883ab857eff79bd5ac2aa31fe27b595abecb4a9c003a2c998447232 ;;
        uv-x86_64-apple-darwin.tar.gz)     echo 2ad79983127ffca7d77b77ce6a24278d7e4f7b817a1acf72fea5f8124b4aac5e ;;
        uv-x86_64-unknown-linux-gnu.tar.gz)  echo e490a6464492183c5d4534a5527fb4440f7f2bb2f228162ad7e4afe076dc0224 ;;
        uv-aarch64-unknown-linux-gnu.tar.gz) echo 03e9fe0a81b0718d0bc84625de3885df6cc3f89a8b6af6121d6b9f6113fb6533 ;;
        *) echo "error: no pinned SHA-256 for $1" >&2; exit 1 ;;
    esac
}

# verify FILE SHA256: stop, naming the file and both hashes, unless FILE has that
# SHA-256 (python3 hashlib: shasum is not on every Linux, sha256sum not on macOS).
# A bad file is deleted, so a rerun downloads it again instead of reusing it.
verify() {
    local have
    have="$(python3 -c 'import hashlib, sys
h = hashlib.sha256()
with open(sys.argv[1], "rb") as f:
    for chunk in iter(lambda: f.read(1 << 20), b""):
        h.update(chunk)
print(h.hexdigest())' "$1")"
    if [ "$have" != "$2" ]; then
        echo "error: checksum mismatch for $1" >&2
        echo "       expected SHA-256 $2" >&2
        echo "       got      SHA-256 $have" >&2
        echo "       the file was deleted; a rerun downloads it again. If it still differs, the" >&2
        echo "       source changed: get the same file elsewhere (the name and hash above identify it)." >&2
        rm -f "$1"
        exit 1
    fi
}

# fetch URL FILE: download FILE (unless already there) and verify it against sha256_of
fetch() {
    local want
    want="$(sha256_of "$(basename "$2")")"
    if [ ! -f "$2" ]; then
        curl -fsSL -o "$2.part" "$1" || { echo "error: download failed: $1" >&2; rm -f "$2.part"; exit 1; }
        mv "$2.part" "$2"
    fi
    verify "$2" "$want"
}

# the host tools the source builds below need; say which is missing up front,
# since a failing configure only writes its reason to a log
# (xz only on Linux: GNU tar runs it for .tar.xz, macOS's bsdtar decompresses them itself)
missing=""
host_tools="git curl python3 make cc c++ m4 tar perl"
[ "$(uname -s)" = Darwin ] || host_tools="$host_tools xz"
for t in $host_tools; do
    command -v "$t" >/dev/null 2>&1 || missing="$missing $t"
done
if [ -n "$missing" ]; then
    echo "error: missing host tools:$missing (the README lists what to install)" >&2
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
    mkdir -p src "gcc-$ver-psx"
    fetch "https://github.com/decompals/old-gcc/releases/download/$OLD_GCC_TAG/$ASSET" "src/$ASSET"
    tar xzf "src/$ASSET" -C "gcc-$ver-psx"
done

# --- MIPS binutils (as, ld, nm, objcopy, objdump, readelf) ---
if [ ! -x binutils-mips/bin/mips-linux-gnu-as ]; then
    echo "== building binutils $BINUTILS_VER for mips-linux-gnu (takes a few minutes) =="
    mkdir -p src && cd src
    fetch "https://ftp.gnu.org/gnu/binutils/binutils-$BINUTILS_VER.tar.xz" "binutils-$BINUTILS_VER.tar.xz"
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
    git -C maspsx checkout -q "$MASPSX_COMMIT" || {
        echo "error: maspsx commit $MASPSX_COMMIT is not in https://github.com/mkst/maspsx" >&2
        rm -rf maspsx; exit 1; }
fi
# git names a commit by the hash of its whole tree, so this checks every file
if [ "$(git -C maspsx rev-parse HEAD)" != "$MASPSX_COMMIT" ] || [ -n "$(git -C maspsx status --porcelain)" ]; then
    echo "error: $APE_TOOLS/maspsx is not maspsx commit $MASPSX_COMMIT (or has local changes)" >&2
    echo "       it is at commit $(git -C maspsx rev-parse HEAD); delete the directory and rerun" >&2
    exit 1
fi

# --- uv + python 3.12 for maspsx ---
# uv comes from its pinned GitHub release asset (checked by SHA-256), not the
# astral.sh install script, and lives in $APE_TOOLS/uv. The pinned uv knows the
# SHA-256 of every Python build it can download and checks it, so the pinned
# Python is verified too; it is installed under $APE_TOOLS/python.
UV="$APE_TOOLS/uv/uv"
export UV_PYTHON_INSTALL_DIR="$APE_TOOLS/python"
if [ ! -x "$UV" ] || [ "$("$UV" --version | cut -d' ' -f2)" != "$UV_VER" ]; then
    case "$(uname -s)/$(uname -m)" in
        Darwin/arm64)          UV_TARGET=aarch64-apple-darwin ;;
        Darwin/x86_64)         UV_TARGET=x86_64-apple-darwin ;;
        Linux/x86_64)          UV_TARGET=x86_64-unknown-linux-gnu ;;
        Linux/aarch64|Linux/arm64) UV_TARGET=aarch64-unknown-linux-gnu ;;
        *) echo "error: no pinned uv build for $(uname -s)/$(uname -m)" >&2; exit 1 ;;
    esac
    echo "== installing uv $UV_VER =="
    mkdir -p src uv
    fetch "https://github.com/astral-sh/uv/releases/download/$UV_VER/uv-$UV_TARGET.tar.gz" "src/uv-$UV_TARGET.tar.gz"
    tar xzf "src/uv-$UV_TARGET.tar.gz" -C uv --strip-components 1
fi
"$UV" python install "$PYTHON_VER" -q
PY="$("$UV" python find --managed-python "$PYTHON_VER")"
# build.sh runs maspsx with this interpreter
mkdir -p pybin && ln -sf "$PY" pybin/python3 && ln -sf "$PY" pybin/python

# --- spimdisasm (pinned): build.sh's first run disassembles the disc into asm/ with it ---
if [ ! -x spimdisasm-venv/bin/singleFileDisasm ]; then
    echo "== installing spimdisasm $SPIMDISASM_VER =="
    "$UV" venv -q --python "$PY" spimdisasm-venv
    "$UV" pip install -q --python spimdisasm-venv/bin/python --require-hashes \
        -r "$REPO/tools/toolchain/requirements-spimdisasm.txt"
fi

# --- win32emu + the original PsyQ 4.1 compiler (MINI3's pinned functions) ---
# Sony's CC1PSX.EXE is not ours to ship: it comes from the image decomp.me itself downloads
# (ghcr.io/decompme/compilers/ps1/psyq4.1), and is checked against the copy every MINI3 match was made with.
if [ ! -x win32emu/win32emu ]; then
    echo "== setting up win32emu (unicorn + pefile) =="
    mkdir -p win32emu
    "$UV" venv -q --python "$PY" win32emu/venv
    "$UV" pip install -q --python win32emu/venv/bin/python --require-hashes \
        -r "$REPO/tools/toolchain/requirements-win32emu.txt"
    cat > win32emu/win32emu <<'SH'
#!/bin/bash
# Run a 32-bit Windows console tool (Unicorn x86 emulation + Python KERNEL32): win32emu TOOL.EXE args...
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec "$here/venv/bin/python" "$here/win32emu.py" "$@"
SH
    chmod +x win32emu/win32emu
fi
cp "$REPO/tools/toolchain/win32emu.py" win32emu/win32emu.py
if [ ! -f psyq-orig/4.1/CC1PSX.EXE ]; then
    echo "== downloading PsyQ 4.1 CC1PSX.EXE (decomp.me compiler image) =="
    mkdir -p psyq-orig/4.1 && tmp="$(mktemp -d)"
    reg=https://ghcr.io/v2/decompme/compilers/ps1/psyq4.1
    tok="$(curl -s "https://ghcr.io/token?scope=repository:decompme/compilers/ps1/psyq4.1:pull" | python3 -c 'import sys, json; print(json.load(sys.stdin)["token"])')"
    hdr=(-H "Authorization: Bearer $tok" -H "Accept: application/vnd.oci.image.index.v1+json, application/vnd.oci.image.manifest.v1+json")
    # the image's linux/amd64 manifest, fetched by its digest (not the moving `latest`
    # tag); a registry blob's name is its SHA-256, so each one is checked against it
    curl -fsSL "${hdr[@]}" -o "$tmp/manifest.json" "$reg/manifests/$PSYQ41_MANIFEST"
    verify "$tmp/manifest.json" "${PSYQ41_MANIFEST#sha256:}"
    for layer in $(python3 -c 'import sys, json; [print(l["digest"]) for l in json.load(open(sys.argv[1]))["layers"]]' "$tmp/manifest.json"); do
        curl -fsSL "${hdr[@]}" -o "$tmp/layer.tar.gz" "$reg/blobs/$layer"
        verify "$tmp/layer.tar.gz" "${layer#sha256:}"
        tar xzf "$tmp/layer.tar.gz" -C "$tmp"
    done
    cp "$tmp/compilers/ps1/psyq4.1/CC1PSX.EXE" psyq-orig/4.1/CC1PSX.EXE && rm -rf "$tmp"
    if [ "$(python3 -c "import hashlib, sys; print(hashlib.sha1(open(sys.argv[1], 'rb').read()).hexdigest())" psyq-orig/4.1/CC1PSX.EXE)" != "$PSYQ41_SHA1" ]; then
        echo "error: PsyQ 4.1 CC1PSX.EXE does not match SHA-1 $PSYQ41_SHA1; MINI3 would not build byte-identical" >&2
        rm -f psyq-orig/4.1/CC1PSX.EXE; exit 1
    fi
fi
verify psyq-orig/4.1/CC1PSX.EXE "$PSYQ41_SHA256"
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
        fetch "https://ftp.gnu.org/gnu/gmp/gmp-$GMP_VER.tar.xz" "gmp-$GMP_VER.tar.xz"
        tar xf "gmp-$GMP_VER.tar.xz"
        rm -rf build-gmp && mkdir build-gmp && cd build-gmp
        "../gmp-$GMP_VER/configure" --prefix="$APE_TOOLS/gmp" --disable-shared \
            > configure.log 2>&1
        make -j"$JOBS" > build.log 2>&1
        make install > install.log 2>&1
        cd ..
    fi
    echo "== building gdb $GDB_VER for mipsel-none-elf (takes a few minutes) =="
    fetch "https://ftp.gnu.org/gnu/gdb/gdb-$GDB_VER.tar.xz" "gdb-$GDB_VER.tar.xz"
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
