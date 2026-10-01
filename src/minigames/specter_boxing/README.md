# `MINIGAME/MINI2/MINI2.EXE`: Specter Boxing

The boxing minigame from the Time Station arcade (room 0x5B, `arcadeGame` 1). The name is the one on its title
screen and the arcade screen, and its save block calls it `specboxing`. It is a separate PS-EXE that
`main:Minigame_Run_80011A2C` loads at 0x80100000. `build.sh mini2` builds it and checks that it is
byte-identical. See [docs/boxing.md](../../../docs/boxing.md) and [docs/boxer.md](../../../docs/boxer.md) for
how it works and [docs/progress/mini2.md](../../../docs/progress/mini2.md) for every function.

| Folder | What is in it |
|---|---|
| `game/` | the game itself (`Boxing_*`) |
| `sound/` | its copy of the main EXE's sound driver (`Snd_*`, `Sound_*`) |
| `system/` | the C runtime entry (`Gcc_main`) |
| `unsorted/` | functions not named yet |

The Psy-Q SDK functions it links are not here: the build links them from Sony's own library objects.
