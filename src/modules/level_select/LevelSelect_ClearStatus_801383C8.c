#include "ctx.h"

extern s32 Room_Stage_80010CC0(s32);
extern void Save_StageStatus_80096660(s32);

typedef struct Pair {
    u8 unk0;
    u8 firstRoom;                       // index into the era table's roomIds of the level's first room: LevelSelect_Update enters it (game.room = roomIds[firstRoom])
} Pair;

typedef struct EntryA {
    Pair pairs[4];                      // per-level pairs
    u8 unk8;
} EntryA;

typedef struct EntryB {
    s16 unk0[150];
    s16 roomIds[24];
} EntryB;

extern EntryA D_801398F4_eraStages[];
extern EntryB D_80138A00_eraTable[];

// Per-level clear status: main's Save_StageStatus_80096660 on the Room_Stage of the level's
// first room (CLEAR_STATUS_*, include/game.h: 1 cleared, 2 every monkey caught). LevelSelect_Main
// draws a badge above the level for 1 (texture v 0..0xF) and, blinking every 15 frames, for 2
// (v 0x10..0x1F); for the cursor level at 2 it also alternates two bottom-left sprites, one with
// the best time and rank icon. The badge is a steady 'Clear' for 1 and a blinking 'All Clear' for 2
// (seen in PCSX-Redux, in-game tests round 14).
// Declared void, but Save_StageStatus's v0 passes through and LevelSelect_Main reads it.
void LevelSelect_ClearStatus_801383C8(s32 era, s32 level) {
    Save_StageStatus_80096660(Room_Stage_80010CC0(D_80138A00_eraTable[era].roomIds[D_801398F4_eraStages[era].pairs[level].firstRoom]));
}
