#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Actor;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s32);

s32 Gimmick_ModelSwapUpdate_8013D3C4(Actor *g) {
    SpawnEntry *entry;
    s32 state;
    s32 idx;
    s32 sub;

    entry = &D_800EC410_game.spawnEntries[g->unk8];
    if (g->unk2 == 0) {
        state = entry->state;
        if (state == 1) {
            g->unk2 = state;
            idx = g->unkC;
            if (idx >= 0) {
                sub = g->unkE;
                if (sub >= 0) {
                    RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[idx], sub);
                } else {
                    D_800B4E24_roomModels[idx].areaMask = 0;
                }
            }
        }
    }
    return 0;
}
