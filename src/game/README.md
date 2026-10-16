# `SCES_015.64`: the main executable

The game's engine and the code every stage shares. It has one C file per function, named after the function and
ending in its address (`Monkey_Draw_8002C9C0.c`). `build.sh main` compiles them, links them with the Psy-Q SDK
objects and the remaining assembly, and checks that the result is byte-identical to `orig/SCES_015.64`.

## Folders

Files are grouped by the subsystem in their name, the text before the first `_`. The rules are in
`tools/src_layout.json`, and `ape.py src-layout` applies them. This grouping is the project's own: nothing
on the disc records the original source files.

| Folder | What is in it |
|---|---|
| `player/` | Spike: movement, actions (`PlayerAct`), state checks (`PlayerCond`), shots, monkey capture |
| `gadgets/` | the gadgets (Stun Club, Time Net, Slingshot, RC car, Magic Punch, radar…) and the tank and boat Spike rides |
| `monkeys/` | the monkeys' AI and actions, and the monkey lamps |
| `enemies/` | ZAKO enemies (`Zako`, `ZakoAI_TypeNN`) and their shots (`EnemyShot`) |
| `camera/` | the follow camera, event cameras, camera scripts |
| `collision/` | collision shapes and ground checks |
| `objects/` | generic object helpers and aim targets |
| `mechanisms/` | the room mechanisms (doors, switches, lifts, bumpers, trampolines…) |
| `rooms/` | room loading, room objects, room models, vehicles and bosses |
| `items/` | room pickups: spawning, drops (life and ammo), collecting |
| `effects/` | particle effects, trails, shadows |
| `graphics/` | models, animation, TIMs, VRAM, ordering tables, GTE and lighting |
| `math/` | vectors and matrices |
| `ui/` | HUD, pause menu, message windows, text and font |
| `core/` | the game loop, room and level transitions, stage clock, Time Attack, training, demos, cutscenes |
| `save/` | save data and the memory card |
| `sound/` | the sound driver (`Snd`) and the game's sound calls (`Sound`) |
| `system/` | CD access and file loading, pads, memory, the C runtime |
| `debug/` | the developers' debug menus and debug text |
| `unsorted/` | functions not named yet (`func_XXXXXXXX.c`), and a few named ones kept here (`Unused_*`, empty stubs, `SetUnreadGlobal`, the crt0 entry) |

`Crt0_Start_800A3740.s` in `unsorted/` is the crt0 entry point, which is hand-written assembly
(`tools/handwritten_asm.json`).
