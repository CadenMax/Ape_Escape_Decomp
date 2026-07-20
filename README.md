# Ape Escape (Europe) Decompilation

Matching decompilation of **Ape Escape (Europe), SCES-01564** for the PlayStation 1.

The build compiles the C in `src/` with the original-era toolchain, assembles the
disassembly in `asm/`, links everything at its exact address, and produces a
`SCES_015.64` that is **byte-identical** to the executable on the disc:

```
sha1: b15a1e38c653524b800b9fb80b4ab17e26a06986  (677,888 bytes)
```

## Progress

![Decompilation progress](progress.svg)

One cell per function in `asm/800.s`, in address order. Green cells are matched
(byte-identical C in `src/`); outlined cells are open and matchable under the
pinned compiler; gray cells wait on the second, GCC 2.8.1-era compiler config;
blue cells are Sony's prebuilt Psy-Q libraries, to be named via signature
matching rather than decompiled (both classes are explained under
[Automated matching](#automated-matching-with-mizuchi)). `build.sh` regenerates
the grid (`ape.py progress`) after every verified build, and the mizuchi merge
step commits it alongside the matches it lands.

## Setup

1. Place your dump of the game in `Ape Escape (Europe)/` as
   `Ape Escape (Europe).bin` (raw MODE2/2352 image; not committed).
2. Install the toolchain (one-time, ~5 minutes, everything goes to `~/ape-tools`,
   no sudo/brew/VM required):

   ```sh
   bash tools/setup_toolchain.sh
   ```

## Build

```sh
bash build.sh
```

Extracts the original EXE from the disc on first run (`orig/`), builds
`build/SCES_015.64`, and verifies the hash. Exits non-zero with a per-function
report on any mismatch. A clean build takes ~10 seconds.

## Test in an emulator

```sh
python3 tools/ape.py build-disc     # injects the built EXE into a disc image
```

Then open `build/Recomp Ape Escape (Europe)/Recomp Ape Escape (Europe).cue`
in DuckStation. The `.sbi` file next to it carries the LibCrypt protection data
the PAL release checks — keep the three files together.

## Pinned toolchain (verified byte-identical)

| stage      | tool                                                | flags            |
|------------|-----------------------------------------------------|------------------|
| preprocess | `cpp` from GCC 2.7.2 PSX ([decompals/old-gcc] 0.17) | `-P -undef -nostdinc -I include` |
| compile    | `cc1` GCC 2.7.2 PSX (Sony Playstation build)        | `-O2 -G8 -quiet` |
| normalize  | [maspsx] @ `42b862c` + `ape.py fix-delay-slots`     | `--aspsx-version=2.79` |
| assemble   | GNU `as` 2.42 (mips-linux-gnu)                      | `-EL -march=r3000 -G0` |

[decompals/old-gcc]: https://github.com/decompals/old-gcc
[maspsx]: https://github.com/mkst/maspsx

`ape.py fix-delay-slots` implements the one ASPSX behaviour maspsx lacks:
splitting a `la`/load/store macro before `j $31` and moving its second half into
the jump delay slot. Without it, address getters/setters assemble one word long.

## Layout

```
src/            one C file per matched function (func_XXXXXXXX.c)
asm/800.s       full disassembly of the loaded image (spimdisasm), ground truth
asm/header.s    the 0x800-byte PS-EXE header
include/        GTE macros + assembler macro definitions
tools/          build machinery (see tools/readme_tool_info.md)
orig/           extracted original EXE + hash (generated, not committed)
build/          build output (generated, not committed)
```

## How the build works (`build.sh`)

1. Each `src/*.c` is compiled standalone through the pinned pipeline.
   **One function per file is a hard rule** — functions were matched
   independently and their extern declarations are not mutually consistent.
2. `ape.py gen-link` parses `asm/800.s`, deletes the asm bodies of every
   C-matched function, splits the remainder into address-labelled chunk
   sections, and generates a linker script that places every chunk and every C
   function at its exact VRAM address with an `ASSERT` after each one — any
   size drift fails the link with the offending function named.
3. `ape.py gen-undefined` synthesizes definitions for address-named symbols
   the image references but never defines (hardware registers, overlay RAM,
   junk `jal` targets inside data-as-code, unlabeled interior addresses).
4. Link → `objcopy -O binary` → `build/SCES_015.64` → sha1 compare
   (`ape.py report-diff` prints per-function diffs on failure).

Notes:
- 64-bit (MIPS III) mnemonics in `800.s` are data that spimdisasm decoded as
  code — an R3000 cannot execute them. `gen_link.py` re-emits those lines as
  `.word` with the original bytes.
- A C function may only replace a merged spimdisasm span (e.g. three tiny
  functions under one `glabel`) if the whole group is decompiled together.
- Functions that emit rodata/data (switch jump tables, string literals) are not
  supported by the link generator yet; it fails loudly if one appears.

## Adding a newly matched function

Drop `src/func_XXXXXXXX.c` containing exactly one function (plus its own extern
declarations) and run `bash build.sh`. If the hash still matches, it's a match.

To get the assembly of a function you want to work on:

```sh
python3 tools/ape.py extract-func-asm                # asm/funcs/<name>.s for every open function
python3 tools/ape.py extract-func-asm func_80012C70  # or just one
```

Or work on it in the browser — one command creates a [decomp.me](https://decomp.me)
scratch preloaded with the function's asm, this project's context, and the matching
compiler settings (`gcc2.7.2-psx`, `-O2 -G8 -Wa,--aspsx-version=2.79` — verified to
reproduce our codegen: uploading an already-matched function scores 100% there):

```sh
python3 tools/ape.py decompme func_80012C70   # prints the scratch URL + a claim link
```

Open functions arrive seeded with decomp.me's server-side m2c output; functions that
already exist in `src/` upload their real source. If decomp.me's Cloudflare happens to
be challenging non-browser clients, the command instead leaves paste-ready pieces in
`build/decompme/` and says so.

## Automated matching with Mizuchi

[Mizuchi](https://github.com/macabeus/mizuchi) (checked out at `~/ape-tools/mizuchi`,
Node in `~/ape-tools/node`) drives Claude + m2c + decomp-permuter + objdiff over the
open functions. `mizuchi.yaml` configures it for this project's pinned pipeline, and
every `build.sh` run refreshes its inputs (`ape.py mizuchi-prep`: `asm/funcs/`,
per-function target objects in `build/funcs/`, `build/mizuchi.map`).

The whole loop is one command — start it and go do something else:

```sh
python3 tools/ape.py mizuchi-batch 10              # one round of the 10 easiest
python3 tools/ape.py mizuchi-batch 10 --rounds 5   # keep going, report after each round
```

Each round: byte-identical baseline build → refresh the embeddings index → pick the
N easiest matchable functions (skipping nop padding, BIOS thunks, COP0 users, switch
jump tables, data or hand-written asm flagged `handwritten instruction` by the
disassembler — e.g. the trig tables around `0x800AB718` that decode as MIPS III
opcodes — data tables whose words decode as jumps to addresses outside PS1 RAM
(the region around `0x800AA000`), anything that failed before, and the two
unmatchable classes below) →
build rich prompts through the Decomp Atlas API → run the pipeline → land every
byte-identical-verified match on `main` (plain `match func_XXXXXXXX` commits) →
open `run-report-*.html` in the browser. Failures go on `mizuchi-out/skip.json`
so later rounds don't re-burn them (`--retry-failed` to reconsider) — but only
genuinely attempted ones: picks whose Claude calls all died before emitting any
code (a usage-limit outage, say) stay eligible, and a round where *every* call
died aborts the batch instead of burning through the queue. `--no-merge`
leaves matches on `mizuchi/<name>` branches instead; land them later with
`python3 tools/ape.py mizuchi-merge`. Auth is the local Claude Code login
(or `ANTHROPIC_API_KEY`).

The picker auto-excludes two classes of function that would only waste tokens
(the original EXE was built with two compiler generations — the regions never
mix codegen styles):

- **Psy-Q library code** (`0x80020BE8`–`0x80031AA0`, ~300 functions): Sony's
  prebuilt 1997 SDK libraries, linked into the game as binaries ("Library
  Programs (c) 1993-1997" copyright string; all of the image's `syscall`s).
  Not Ape Escape code — to be *named* via signature matching, not decompiled.
- **Split-camp codegen** (~1,000 functions): game code whose shapes the
  pinned toolchain provably cannot emit — globals addressed through a
  compiler-allocated register (stores via `%lo(sym)($v0)`, loads whose base
  register differs from the destination, `lui`+`addiu %lo` bases used only
  via constant offsets), the same shapes on raw addresses (scratchpad or
  hardware regs), epilogues that fill the `jr` delay slot with the `$sp`
  restore at the cost of a load-hazard `nop`, and divisions expanded with
  GNU-as break traps (`break 7` divide-by-zero / `break 6` overflow checks
  via `$at`; maspsx expands `div` trap-less, and its `--expand-div` inserts a
  reuse `nop` the originals lack — see `src/func_800A0BEC.c`). GCC 2.7.2 only
  emits assembler macros for constant addresses (expanded with `$at`, or the
  destination register, by ASPSX/maspsx). Detection is `_needs_split_codegen`
  in `tools/ape.py`, validated against every matched function — the single
  hit, `func_800A0BEC`, is the div-trap proof case, deliberately matched with
  handwritten asm reproducing the traps; these wait on a second, GCC
  2.8.1-era compiler config.

Among what remains, the picker tries the safest functions first: ones with no
constant-address access at all (pure computation over args/stack), where the
two compiler camps are indistinguishable.

`python3 tools/ape.py mizuchi-status` answers "how's it going?" from anywhere:
whether a batch is running, each function's state in the current round
(pending/matched/landed), matched-vs-open totals, and the latest report. While a
batch runs, matches also show up live as `match func_XXXXXXXX` commits/branches
in git.

For hand-driven work, Decomp Atlas is the browser UI (function scoring, embeddings
map, prompt builder — note the pink/white "has C code" coloring only shows when
nothing is selected in the sidebar/chart):

```sh
export PATH="$HOME/ape-tools/node/bin:$HOME/ape-tools/pybin:$PATH"
cd ~/ape-tools/mizuchi
CFG=~/Documents/_dev/Ape_Escape_Decomp/mizuchi.yaml

npm start -- index-codebase --config $CFG   # refresh mizuchi-db.json (embeddings)
npm start -- atlas --config $CFG            # Decomp Atlas at http://localhost:3000
npm start -- run --config $CFG              # run the pipeline on saved prompts
```

`include/ctx.h` holds the shared typedefs + GTE macros both Mizuchi and the
standalone build compile against; the integrator writes matches as
`#include "ctx.h"` + the code to `src/<name>.c`. Run reports and the Claude
response cache live in `mizuchi-out/`.
