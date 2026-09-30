#include "ctx.h"

extern s32 Room_Level_80010CC0(s32);
extern void Save_LevelStatus_80096660(s32);

typedef struct Pair {
    u8 unk0;
    u8 unk1;
} Pair;

typedef struct EntryA {
    Pair unk0[4];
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
// 1 draws the other half of the badge texture (v 0..0xF), probably "Clear"
// without all monkeys; not observed yet.
void LevelSelect_ClearStatus_801383C8(s32 arg0, s32 arg1) {
    Save_LevelStatus_80096660(Room_Level_80010CC0(D_80138A00_eraTable[arg0].roomIds[D_801398F4_eraLevels[arg0].unk0[arg1].unk1]));
}
