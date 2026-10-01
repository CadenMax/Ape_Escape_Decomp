# `MINIGAME/MINI1/MINI1.EXE`: Ski Kidz Racing

The ski-racing minigame from the Time Station arcade (room 0x5B, `arcadeGame` 0). The name is the one on its
own title screen, which was checked in PCSX-Redux. It is a separate PS-EXE that `main:Minigame_Run_80011A2C`
loads at 0x80100000. `build.sh mini1` builds it and checks that it is byte-identical. See
[docs/ski.md](../../../docs/ski.md) for how it works and [docs/progress/mini1.md](../../../docs/progress/mini1.md)
for every function.

| Folder | What is in it |
|---|---|
| `game/` | the game itself (`Ski_*`) |
| `sound/` | its copy of the main EXE's sound driver (`Snd_*`, `Sound_*`) |
| `system/` | the C runtime entry (`Gcc_main`) |
| `unsorted/` | functions not named yet |

The Psy-Q SDK functions it links are not here: the build links them from Sony's own library objects.
