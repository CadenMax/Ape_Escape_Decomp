# `MINIGAME/MINI3/MINI3.EXE`: the banana minigame

A rhythm "copy the dance" game with three monkey cheerleaders, described in [docs/banana.md](../../../docs/banana.md).
The PAL main EXE never launches it, so there is no title screen to take a name from. "Banana" is the only name
the disc gives it: the `BANANA.DAT` / `BANANA.TMS` files in its directory and a `Banana` string in the EXE. Its
PS-EXE header says it was built for Japan. Some of its functions only match under the original PsyQ 4.1 compiler, which the build runs for them. `build.sh mini3`
builds it and checks that it is byte-identical. See [docs/progress/mini3.md](../../../docs/progress/mini3.md) for
every function.

| Folder | What is in it |
|---|---|
| `game/` | the game itself (`Banana_*`) |
| `psyq/` | Psy-Q library functions (libgpu, libpad, libcd, libetc) from an older SDK than the main EXE's, decompiled as C |
| `system/` | the C runtime entry (`Gcc_main`) |
| `unsorted/` | `Crt0_Start_801075F4.s`, the crt0 entry point, which is hand-written assembly (`tools/handwritten_asm.json`) |
