// stageids.h: stage ids (Game.stage, D_800A8290_rooms[room].stage, Room_Stage_80010CC0) and stage kinds
// (Game.stageKind, D_800A8290_rooms[room].kind, Room_Kind_80010CA4).
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef STAGEIDS_H
#define STAGEIDS_H

// Stage ids, named from the game's own stage-name strings. Two overlays map a stage id to a name with the same
// table: the briefing (bns.021800 D_8013B48C_stageNameIndex into D_8013AF50_stageNames, which Briefing_Main_8013683C
// copies into Game.stageName) and the memory-card menu (bns.00E000 D_8013AF50_stageNameIndex into
// D_8013AE10_stageNames). The level select's era table (bns.027800, docs/level-select.md) pairs the same names with
// the room codes, and the room table D_800A8290_rooms gives each room's stage id; all three agree. The PAL game
// shows these names (pause STATUS "Stage 1-1 Ancient Plain", docs/level-select.md).
// Specter Land is one stage name with six ids, one per room group (the AMUSEA ... AMUSEF room codes): the save keeps
// one clear status, best time and monkey count for 0x18-0x1D (Save_StageStatus_80096660, Stage_MonkeyCount_800966CC).
// Not named: 0 (room 0), 0x12 (no room, no name), 0x13 (room 0x34, which has no room code), 0x17 (no room; both name
// tables give it "TV Tower"), 0x22 (room 0x69).
#define STAGE_ANCIENT_PLAIN 0x01        // AWORLD1
#define STAGE_RAINING_LAKE 0x02         // DINOWA1
#define STAGE_DINOSAUR_VALLEY 0x03      // DINOWB1-3
#define STAGE_JUNGLE_RIVER 0x04         // JUNGLE1-5
#define STAGE_DARK_RUINS 0x05           // RUINSA1-4
#define STAGE_CRYPTIC_RELICS 0x06       // RUINSB1-4
#define STAGE_BUZZ_ATTACK_1 0x07        // DIMA1, "Buzz Attack Part 1"
#define STAGE_PRIMITIVE_BEACH 0x08      // KAIGAN1-2
#define STAGE_PRIMITIVE_OCEAN 0x09      // SUICYU1-2
#define STAGE_DEXTERS_ISLAND 0x0A       // WORMHL1-5
#define STAGE_FROZEN_OCEAN 0x0B         // SNOWYA1
#define STAGE_ICICLE_CAVE 0x0C          // SNOWYB1-3
#define STAGE_MONKEY_HOT_SPRINGS 0x0D   // SNOWYC1-3
#define STAGE_BUZZ_ATTACK_2 0x0E        // DIMB1, "Buzz Attack Part 2"
#define STAGE_TRANQUIL_TEMPLE 0x0F      // CIVILA1-3
#define STAGE_GREAT_WALL 0x10           // CIVILB1-5, "The Great Wall"
#define STAGE_TRICK_CASTLE 0x11         // CASTLE1-7
#define STAGE_URBAN_CITY 0x14           // MACHIA1-3
#define STAGE_SPECTERS_FACTORY 0x15     // PLANTB1-7
#define STAGE_TV_TOWER 0x16             // BUILDA1-4, BUILDC1-2
#define STAGE_SPECTER_LAND_A 0x18       // AMUSEA1 (room 0x45)
#define STAGE_SPECTER_LAND_B 0x19       // AMUSEB1 (room 0x46)
#define STAGE_SPECTER_LAND_C 0x1A       // AMUSEC1 (room 0x47)
#define STAGE_SPECTER_LAND_D 0x1B       // AMUSED1-5 (rooms 0x48-0x4C)
#define STAGE_SPECTER_LAND_E 0x1C       // AMUSEE1 (room 0x4D)
#define STAGE_SPECTER_LAND_F 0x1D       // AMUSEF1-9 (rooms 0x4E-0x56)
#define STAGE_FINAL_GET 0x1E            // EXSTG1
// Ids with no stage name (index -1 in both tables), named from their rooms: the Time Station's rooms SELECT1-4
// (room 0x58 is the Time Station in the running game, docs/level-select.md; GAME_MODE_TIME_STATION), the gadget
// training rooms TUTO1-7 (GAME_MODE_TRAINING, docs/game-modes.md) and the attract-demo rooms 0x63-0x68
// (0x63 + Game.demoIdx, GAME_MODE_ATTRACT_DEMO).
#define STAGE_TIME_STATION 0x1F         // SELECT1-4 (rooms 0x58-0x5B)
#define STAGE_TRAINING 0x20             // TUTO1-7 (rooms 0x5C-0x62)
#define STAGE_ATTRACT_DEMO 0x21         // rooms 0x63-0x68

// Stage kinds: D_800A8290_rooms[room].kind. The rooms of kinds 1-5, 7 and 10-12 are exactly one era of the level
// select's era table (bns.027800 D_80138A00_eraTable, docs/level-select.md), named here after that era's code; kind 3 covers
// both Buzz Attack races (DSPACE1 and DSPACE2, rooms DIMA1 and DIMB1), the kind Stage_IsTimed_80097758 tests (a
// timed race in PCSX-Redux). Kinds 13-15 are named after their rooms as the stage ids above. Not named: 6 and 8
// (no room has them), 9 (room 0x34 only).
#define STAGE_KIND_MESOZOIC 1           // Ancient Plain, Raining Lake, Dinosaur Valley
#define STAGE_KIND_CENOZOIC 2           // Jungle River, Dark Ruins, Cryptic Relics
#define STAGE_KIND_DSPACE 3             // the two Buzz Attack races
#define STAGE_KIND_PRIMITIVE 4          // Primitive Beach, Primitive Ocean, Dexter's Island
#define STAGE_KIND_ICEWORLD 5           // Frozen Ocean, Icicle Cave, Monkey Hot Springs
#define STAGE_KIND_PROGRESS 7           // Tranquil Temple, The Great Wall, Trick Castle
#define STAGE_KIND_SPECTOR 10           // Urban City, Specter's Factory, TV Tower
#define STAGE_KIND_AMPARK 11            // Specter Land
#define STAGE_KIND_EXSTAGE 12           // Final Get
#define STAGE_KIND_TIME_STATION 13      // SELECT1-4 (STAGE_TIME_STATION)
#define STAGE_KIND_ATTRACT_DEMO 14      // rooms 0x63-0x68 (STAGE_ATTRACT_DEMO)
#define STAGE_KIND_TRAINING 15          // TUTO1-7 (STAGE_TRAINING), and room 0x69 (stage 0x22)

#endif
