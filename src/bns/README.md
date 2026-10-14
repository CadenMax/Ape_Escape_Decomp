# `KKIIDDZZ.BNS`: the module container

`KKIIDDZZ.BNS` has no header. It holds 50 sector-aligned modules that the game loads one at a time into a few shared
address slots: the game-mode modules at 0x80136000, a stage's room code at 0x8013D000, room 0x56's second module
at 0x80144000, and the debug cutscene viewer at 0x80146000. Each module is built as its own image, `build.sh bns.<OFFSET>`, from
`orig/bns.<OFFSET>.bin`, and checked byte-identical like the rest of the disc.

Every folder starts with the module's byte offset in the container, which is also its image key. A name follows
only where the module's identity is proven: the game mode or room that loads it (seen in PCSX-Redux where
[docs/game-modes.md](../../docs/game-modes.md) marks it ✓), the game's own text, or its code. Stage names are the
game's own spelling from the level select ([docs/level-select.md](../../docs/level-select.md)). The names come
from `bns_dirs` in `tools/src_layout.json`.

The load address and how it is known come from `tools/bns_segments.json` (`ape.py bns-segments`):
- `relink`: a Psy-Q module inside it relinked byte-exact there;
- `proven` / `likely`: its own calls land on function starts;
- `runtime`: its bytes were found at that address in RAM.

| Folder | Loads at | What it is |
|---|---|---|
| [`000000_cutscene`](000000_cutscene) | 0x80136000 (proven) | Cutscene player: the story scenes of mode 0x1A and the cutscenes stages request |
| [`007000_boot`](007000_boot) | 0x80136000 (proven) | Boot (modes 0/1): boot screens, disc check, controller notice; also mode 2 |
| [`009800_title`](009800_title) | 0x80136000 (likely; ran there in PCSX-Redux) | Title screen (mode 3): NEW GAME / LOAD GAME |
| [`00B800_sound_test`](00B800_sound_test) | 0x80136000 (likely) | Sound Test (mode 5), "Sound Test Main Menu" |
| [`00C800_stage0_demo`](00C800_stage0_demo) | 0x80136000 (runtime) | "STAGE0 Demo" screen (mode 7); nothing in the game sets mode 7 |
| [`00D000_cutscene_viewer`](00D000_cutscene_viewer) | 0x80146000 (likely) | Debug cutscene viewer: a 12-row menu that plays in-stage cutscenes; no mode loads it |
| [`00E000_memory_card`](00E000_memory_card) | 0x80136000 (relink) | Memory card screens (modes 0xE/0x15/0x16/0x23) |
| [`01D800_results`](01D800_results) | 0x80136000 (proven) | Results after a stage (modes 0xC/0x14/0x19): "ALL CLEAR!", Time Attack times, race result |
| [`021800_briefing`](021800_briefing) | 0x80136000 (proven) | Briefing before a stage (modes 8/0xA/0x12/0x17): era intro, rules, Time Attack goal |
| [`027800_level_select`](027800_level_select) | 0x80136000 (proven) | Level select (mode 9) |
| [`02B800_game_over`](02B800_game_over) | 0x80136000 (likely; ran there in PCSX-Redux) | Screen shown when lives run out (mode 0xF, set by `Game_InGame`): GAME OVER with Specter standing over the knocked-out Spike, seen in PCSX-Redux (in-game tests round 10) |
| [`02D000_new_gadget`](02D000_new_gadget) | 0x80136000 (proven) | New gadget screen (mode 0x10): spins the gadget just won, then its training room |
| [`030000_raining_lake`](030000_raining_lake) | 0x8013D000 (proven) | Raining Lake (room 0x02) |
| [`033000_dinosaur_valley`](033000_dinosaur_valley) | 0x8013D000 (proven) | Dinosaur Valley (rooms 0x03-0x05; demo room 0x63) |
| [`037800_jungle_river`](037800_jungle_river) | 0x8013D000 (proven) | Jungle River (rooms 0x06-0x0A; demo room 0x64) |
| [`03E000_dark_ruins`](03E000_dark_ruins) | 0x8013D000 (proven) | Dark Ruins (rooms 0x0B-0x0E) |
| [`042800_cryptic_relics`](042800_cryptic_relics) | 0x8013D000 (likely) | Cryptic Relics (rooms 0x0F-0x12; demo room 0x65) |
| [`044800_primitive_beach`](044800_primitive_beach) | 0x8013D000 (proven) | Primitive Beach (rooms 0x14-0x15; demo room 0x66) |
| [`046800_primitive_ocean`](046800_primitive_ocean) | 0x8013D000 (proven) | Primitive Ocean (rooms 0x16-0x17) |
| [`04B800_frozen_ocean`](04B800_frozen_ocean) | 0x8013D000 (proven) | Frozen Ocean (room 0x1D) |
| [`050800_icicle_cave`](050800_icicle_cave) | 0x8013D000 (proven) | Icicle Cave (rooms 0x1E-0x20) |
| [`056000_monkey_hot_springs`](056000_monkey_hot_springs) | 0x8013D000 (proven) | Monkey Hot Springs (rooms 0x21-0x23) |
| [`05A800_tranquil_temple`](05A800_tranquil_temple) | 0x8013D000 (proven) | Tranquil Temple (rooms 0x25-0x27) |
| [`05D800_the_great_wall`](05D800_the_great_wall) | 0x8013D000 (proven) | The Great Wall (rooms 0x28-0x2C) |
| [`062800_trick_castle`](062800_trick_castle) | 0x8013D000 (proven) | Trick Castle (rooms 0x2D-0x33) |
| [`06B800_dexters_island`](06B800_dexters_island) | 0x8013D000 (proven) | Dexter's Island (rooms 0x18-0x1C) |
| [`073000_urban_city`](073000_urban_city) | 0x8013D000 (proven) | Urban City (rooms 0x35-0x37; demo room 0x67) |
| [`078000_specters_factory_rooms38_3a`](078000_specters_factory_rooms38_3a) | 0x8013D000 (proven) | Specter's Factory, rooms 0x38-0x3A |
| [`07D000_specters_factory_rooms3b_3e`](07D000_specters_factory_rooms3b_3e) | 0x8013D000 (proven) | Specter's Factory, rooms 0x3B-0x3E |
| [`082800_tv_tower_rooms3f_43`](082800_tv_tower_rooms3f_43) | 0x8013D000 (proven) | TV Tower, rooms 0x3F-0x43 |
| [`08A800_tv_tower_room44`](08A800_tv_tower_room44) | 0x8013D000 (proven) | TV Tower, room 0x44 (the boss) |
| [`092000_specter_land_room45`](092000_specter_land_room45) | 0x8013D000 (runtime) | Specter Land, room 0x45 |
| [`092800_specter_land_room46`](092800_specter_land_room46) | 0x8013D000 (proven) | Specter Land, room 0x46 |
| [`098000_specter_land_room47`](098000_specter_land_room47) | 0x8013D000 (proven) | Specter Land, room 0x47 |
| [`09C000_specter_land_rooms48_4c`](09C000_specter_land_rooms48_4c) | 0x8013D000 (proven) | Specter Land, rooms 0x48-0x4C |
| [`0A2800_specter_land_room4d`](0A2800_specter_land_room4d) | 0x8013D000 (runtime) | Specter Land, room 0x4D |
| [`0A3000_specter_land_rooms4e_50_52_54_55`](0A3000_specter_land_rooms4e_50_52_54_55) | 0x8013D000 (proven) | Specter Land, rooms 0x4E-0x50, 0x52, 0x54, 0x55 |
| [`0AB000_specter_land_room53`](0AB000_specter_land_room53) | 0x8013D000 (proven) | Specter Land, room 0x53 |
| [`0B0000_specter_land_room56`](0B0000_specter_land_room56) | 0x8013D000 (proven) | Specter Land, room 0x56 (the final boss) |
| [`0B7000_specter_land_room56_gimmicks`](0B7000_specter_land_room56_gimmicks) | 0x80144000 (runtime) | Specter Land, room 0x56's second module (its gimmicks, at 0x80144000) |
| [`0B9000_specter_land_room51`](0B9000_specter_land_room51) | 0x8013D000 (proven) | Specter Land, room 0x51 |
| [`0BC000_final_get`](0BC000_final_get) | 0x8013D000 (proven) | Final Get (room 0x57) |
| [`0C2000_buzz_attack`](0C2000_buzz_attack) | 0x8013D000 (runtime) | Buzz Attack races (rooms 0x13 and 0x24) |
| [`0C3000_time_station`](0C3000_time_station) | 0x8013D000 (runtime) | Time Station hub and training rooms (0x58, 0x5A-0x62) |
| [`0C4800_galaxy_monkey`](0C4800_galaxy_monkey) | 0x80136000 (proven) | Galaxy Monkey arcade game (mode 0x21) |
| [`0CF000_fmv_player`](0CF000_fmv_player) | 0x80136000 (relink) | FMV player (mode 0x1B): an MDEC stream player |
| [`0D2000_monkey_book`](0D2000_monkey_book) | 0x80136000 (proven) | Monkey Book (mode 0x1C) |
| [`0D5800_credits`](0D5800_credits) | 0x80136000 (likely; ran there in PCSX-Redux) | Credits (modes 0x1D/0x1E): the staff roll, ending on the "Sony Computer Entertainment Inc." caption |
| [`0D8000`](0D8000) | 0x80136000 (likely; ran there in PCSX-Redux) | Not reached by any game route: modes 0x1F/0x20 point at it but nothing sets them. Forced in PCSX-Redux, mode 0x1F shows a notice ("Take a sneak peek at three other gadgets in the Training Room!", with the Time Station map) and mode 0x20 a promotional picture: "Thanks for playing!", the Ape Escape logo and four points ending in "Summer '99 release" (in-game tests round 10) |
| [`0D9000_demo_room`](0D9000_demo_room) | 0x80136000 (runtime) | Demo-room handler: plays demo room 0x63 + n; never loaded by the retail game |
