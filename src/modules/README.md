# `KKIIDDZZ.BNS`: the module container

`KKIIDDZZ.BNS` has no header. It holds 50 sector-aligned modules that the game loads one at a time into a few shared
address slots: the game-mode modules at 0x80136000, a stage's room code at 0x8013D000, room 0x56's second module
at 0x80144000, and the debug cutscene viewer at 0x80146000. Each module is built as its own image, `build.sh bns.<OFFSET>`, from
`orig/bns.<OFFSET>.bin`, and checked byte-identical like the rest of the disc.

Every folder is named after what the module is, proven by the game mode or room that loads it (seen in PCSX-Redux
where [docs/game-modes.md](../../docs/game-modes.md) marks it ✓), the game's own text, or its code. Stage names are
the game's own spelling from the level select ([docs/level-select.md](../../docs/level-select.md)). A module is
identified by its byte offset in the container, which is also its image key (`bns.<OFFSET>`, as in
`build.sh bns.03E000`); `bns_dirs` in `tools/src_layout.json` maps each offset to its folder, and the table below
lists both.

The load address and how it is known come from `tools/bns_segments.json` (`ape.py bns-segments`):
- `relink`: a Psy-Q module inside it relinked byte-exact there;
- `proven` / `likely`: its own calls land on function starts;
- `runtime`: its bytes were found at that address in RAM.

| Folder | Disc offset (image key) | Loads at | What it is |
|---|---|---|---|
| [`cutscene`](cutscene) | 0x000000 (`bns.000000`) | 0x80136000 (proven) | Cutscene player: the story scenes of mode 0x1A and the cutscenes stages request |
| [`boot`](boot) | 0x007000 (`bns.007000`) | 0x80136000 (proven) | Boot (modes 0/1): boot screens, disc check, controller notice; also mode 2 |
| [`title`](title) | 0x009800 (`bns.009800`) | 0x80136000 (likely; ran there in PCSX-Redux) | Title screen (mode 3): NEW GAME / LOAD GAME |
| [`sound_test`](sound_test) | 0x00B800 (`bns.00B800`) | 0x80136000 (likely) | Sound Test (mode 5), "Sound Test Main Menu" |
| [`stage0_demo`](stage0_demo) | 0x00C800 (`bns.00C800`) | 0x80136000 (runtime) | "STAGE0 Demo" screen (mode 7); nothing in the game sets mode 7 |
| [`cutscene_viewer`](cutscene_viewer) | 0x00D000 (`bns.00D000`) | 0x80146000 (likely) | Debug cutscene viewer: a 12-row menu that plays in-stage cutscenes; no mode loads it |
| [`memory_card`](memory_card) | 0x00E000 (`bns.00E000`) | 0x80136000 (relink) | Memory card screens (modes 0xE/0x15/0x16/0x23) |
| [`results`](results) | 0x01D800 (`bns.01D800`) | 0x80136000 (proven) | Results after a stage (modes 0xC/0x14/0x19): "ALL CLEAR!", Time Attack times, race result |
| [`briefing`](briefing) | 0x021800 (`bns.021800`) | 0x80136000 (proven) | Briefing before a stage (modes 8/0xA/0x12/0x17): era intro, rules, Time Attack goal |
| [`level_select`](level_select) | 0x027800 (`bns.027800`) | 0x80136000 (proven) | Level select (mode 9) |
| [`game_over`](game_over) | 0x02B800 (`bns.02B800`) | 0x80136000 (likely; ran there in PCSX-Redux) | Screen shown when lives run out (mode 0xF, set by `Game_InGame`): GAME OVER with Specter standing over the knocked-out Spike, seen in PCSX-Redux (in-game tests round 10) |
| [`new_gadget`](new_gadget) | 0x02D000 (`bns.02D000`) | 0x80136000 (proven) | New gadget screen (mode 0x10): spins the gadget just won, then its training room |
| [`raining_lake`](raining_lake) | 0x030000 (`bns.030000`) | 0x8013D000 (proven) | Raining Lake (room 0x02) |
| [`dinosaur_valley`](dinosaur_valley) | 0x033000 (`bns.033000`) | 0x8013D000 (proven) | Dinosaur Valley (rooms 0x03-0x05; demo room 0x63) |
| [`jungle_river`](jungle_river) | 0x037800 (`bns.037800`) | 0x8013D000 (proven) | Jungle River (rooms 0x06-0x0A; demo room 0x64) |
| [`dark_ruins`](dark_ruins) | 0x03E000 (`bns.03E000`) | 0x8013D000 (proven) | Dark Ruins (rooms 0x0B-0x0E) |
| [`cryptic_relics`](cryptic_relics) | 0x042800 (`bns.042800`) | 0x8013D000 (likely) | Cryptic Relics (rooms 0x0F-0x12; demo room 0x65) |
| [`primitive_beach`](primitive_beach) | 0x044800 (`bns.044800`) | 0x8013D000 (proven) | Primitive Beach (rooms 0x14-0x15; demo room 0x66) |
| [`primitive_ocean`](primitive_ocean) | 0x046800 (`bns.046800`) | 0x8013D000 (proven) | Primitive Ocean (rooms 0x16-0x17) |
| [`frozen_ocean`](frozen_ocean) | 0x04B800 (`bns.04B800`) | 0x8013D000 (proven) | Frozen Ocean (room 0x1D) |
| [`icicle_cave`](icicle_cave) | 0x050800 (`bns.050800`) | 0x8013D000 (proven) | Icicle Cave (rooms 0x1E-0x20) |
| [`monkey_hot_springs`](monkey_hot_springs) | 0x056000 (`bns.056000`) | 0x8013D000 (proven) | Monkey Hot Springs (rooms 0x21-0x23) |
| [`tranquil_temple`](tranquil_temple) | 0x05A800 (`bns.05A800`) | 0x8013D000 (proven) | Tranquil Temple (rooms 0x25-0x27) |
| [`the_great_wall`](the_great_wall) | 0x05D800 (`bns.05D800`) | 0x8013D000 (proven) | The Great Wall (rooms 0x28-0x2C) |
| [`trick_castle`](trick_castle) | 0x062800 (`bns.062800`) | 0x8013D000 (proven) | Trick Castle (rooms 0x2D-0x33) |
| [`dexters_island`](dexters_island) | 0x06B800 (`bns.06B800`) | 0x8013D000 (proven) | Dexter's Island (rooms 0x18-0x1C) |
| [`urban_city`](urban_city) | 0x073000 (`bns.073000`) | 0x8013D000 (proven) | Urban City (rooms 0x35-0x37; demo room 0x67) |
| [`specters_factory_rooms38_3a`](specters_factory_rooms38_3a) | 0x078000 (`bns.078000`) | 0x8013D000 (proven) | Specter's Factory, rooms 0x38-0x3A |
| [`specters_factory_rooms3b_3e`](specters_factory_rooms3b_3e) | 0x07D000 (`bns.07D000`) | 0x8013D000 (proven) | Specter's Factory, rooms 0x3B-0x3E |
| [`tv_tower_rooms3f_43`](tv_tower_rooms3f_43) | 0x082800 (`bns.082800`) | 0x8013D000 (proven) | TV Tower, rooms 0x3F-0x43 |
| [`tv_tower_room44`](tv_tower_room44) | 0x08A800 (`bns.08A800`) | 0x8013D000 (proven) | TV Tower, room 0x44 (the boss) |
| [`specter_land_room45`](specter_land_room45) | 0x092000 (`bns.092000`) | 0x8013D000 (runtime) | Specter Land, room 0x45 |
| [`specter_land_room46`](specter_land_room46) | 0x092800 (`bns.092800`) | 0x8013D000 (proven) | Specter Land, room 0x46 |
| [`specter_land_room47`](specter_land_room47) | 0x098000 (`bns.098000`) | 0x8013D000 (proven) | Specter Land, room 0x47 |
| [`specter_land_rooms48_4c`](specter_land_rooms48_4c) | 0x09C000 (`bns.09C000`) | 0x8013D000 (proven) | Specter Land, rooms 0x48-0x4C |
| [`specter_land_room4d`](specter_land_room4d) | 0x0A2800 (`bns.0A2800`) | 0x8013D000 (runtime) | Specter Land, room 0x4D |
| [`specter_land_rooms4e_50_52_54_55`](specter_land_rooms4e_50_52_54_55) | 0x0A3000 (`bns.0A3000`) | 0x8013D000 (proven) | Specter Land, rooms 0x4E-0x50, 0x52, 0x54, 0x55 |
| [`specter_land_room53`](specter_land_room53) | 0x0AB000 (`bns.0AB000`) | 0x8013D000 (proven) | Specter Land, room 0x53 |
| [`specter_land_room56`](specter_land_room56) | 0x0B0000 (`bns.0B0000`) | 0x8013D000 (proven) | Specter Land, room 0x56 (the final boss) |
| [`specter_land_room56_mechanisms`](specter_land_room56_mechanisms) | 0x0B7000 (`bns.0B7000`) | 0x80144000 (runtime) | Specter Land, room 0x56's second module (its mechanisms, at 0x80144000) |
| [`specter_land_room51`](specter_land_room51) | 0x0B9000 (`bns.0B9000`) | 0x8013D000 (proven) | Specter Land, room 0x51 |
| [`final_get`](final_get) | 0x0BC000 (`bns.0BC000`) | 0x8013D000 (proven) | Final Get (room 0x57) |
| [`buzz_attack`](buzz_attack) | 0x0C2000 (`bns.0C2000`) | 0x8013D000 (runtime) | Buzz Attack races (rooms 0x13 and 0x24) |
| [`time_station`](time_station) | 0x0C3000 (`bns.0C3000`) | 0x8013D000 (runtime) | Time Station hub and training rooms (0x58, 0x5A-0x62) |
| [`galaxy_monkey`](galaxy_monkey) | 0x0C4800 (`bns.0C4800`) | 0x80136000 (proven) | Galaxy Monkey arcade game (mode 0x21) |
| [`fmv_player`](fmv_player) | 0x0CF000 (`bns.0CF000`) | 0x80136000 (relink) | FMV player (mode 0x1B): an MDEC stream player |
| [`monkey_book`](monkey_book) | 0x0D2000 (`bns.0D2000`) | 0x80136000 (proven) | Monkey Book (mode 0x1C) |
| [`credits`](credits) | 0x0D5800 (`bns.0D5800`) | 0x80136000 (likely; ran there in PCSX-Redux) | Credits (modes 0x1D/0x1E): the staff roll, ending on the "Sony Computer Entertainment Inc." caption |
| [`notice_screen`](notice_screen) | 0x0D8000 (`bns.0D8000`) | 0x80136000 (likely; ran there in PCSX-Redux) | Not reached by any game route: modes 0x1F/0x20 point at it but nothing sets them. Forced in PCSX-Redux, mode 0x1F shows a notice ("Take a sneak peek at three other gadgets in the Training Room!", with the Time Station map) and mode 0x20 a promotional picture: "Thanks for playing!", the Ape Escape logo and four points ending in "Summer '99 release" (in-game tests round 10) |
| [`demo_room`](demo_room) | 0x0D9000 (`bns.0D9000`) | 0x80136000 (runtime) | Demo-room handler: plays demo room 0x63 + n; never loaded by the retail game |
