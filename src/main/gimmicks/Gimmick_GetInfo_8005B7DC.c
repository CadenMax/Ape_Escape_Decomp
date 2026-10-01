#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} EntryA;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} OutVec;

extern Game D_800EC410_game;

s32 Gimmick_GetInfo_8005B7DC(s16 idx, OutVec *out) {
    s32 i;
    s32 total;

    total = 0;
    for (i = 0; i < D_800EC410_game.spawnGroupCount; i++) {
        total += ((EntryA *)D_800EC410_game.spawnGroups)[i].unk0;
    }
    if (idx >= total) {
        return -1;
    }
    out->unk0 = D_800EC410_game.spawnEntries[idx].type;
    out->unk2 = D_800EC410_game.spawnEntries[idx].state;
    out->unk4 = D_800EC410_game.spawnEntries[idx].roomObj;
    return 0;
}
