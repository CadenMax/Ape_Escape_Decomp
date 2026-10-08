#include "ctx.h"

extern s32 Room_Level_80010CC0(s32);
extern void Save_LevelStatus_80096660(s32);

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

extern EntryA D_801398F4_eraLevels[];
extern EntryB D_80138A00_eraTable[];

// Per-level clear status (main's Save_LevelStatus_80096660 on the level's number). 2 was
// observed in PCSX-Redux on every level of a save with all monkeys caught
// (stage briefing: monkeys 6/6): the badge reads "All Clear" and the bottom
// left alternates "Best Time" with "Press START button for Time Attack".
// 1 draws the other half of the badge texture (v 0..0xF); not observed yet.
// Declared void, but Save_LevelStatus's v0 passes through and LevelSelect_Main reads it.
void LevelSelect_ClearStatus_801383C8(s32 era, s32 level) {
    Save_LevelStatus_80096660(Room_Level_80010CC0(D_80138A00_eraTable[era].roomIds[D_801398F4_eraLevels[era].pairs[level].firstRoom]));
}
