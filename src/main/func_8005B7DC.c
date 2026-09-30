#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} EntryA;

typedef struct SpawnEntry {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad[0x12];
} EntryB;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} OutVec;

extern Game D_800EC410;

s32 func_8005B7DC(s16 arg0, OutVec *arg1) {
    s32 i;
    s32 total;

    total = 0;
    for (i = 0; i < D_800EC410.spawnGroupCount; i++) {
        total += ((EntryA *)D_800EC410.spawnGroups)[i].unk0;
    }
    if (arg0 >= total) {
        return -1;
    }
    arg1->unk0 = D_800EC410.spawnEntries[arg0].unk0;
    arg1->unk2 = D_800EC410.spawnEntries[arg0].unk2;
    arg1->unk4 = D_800EC410.spawnEntries[arg0].unk4;
    return 0;
}
