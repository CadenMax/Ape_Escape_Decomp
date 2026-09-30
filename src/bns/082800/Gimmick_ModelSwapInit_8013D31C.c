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

s32 Gimmick_ModelSwapInit_8013D31C(Actor *arg0) {
    s32 temp_a0;
    s32 temp_a1;
    SpawnEntry *e;

    arg0->unk6 = 0;
    e = &D_800EC410_game.spawnEntries[arg0->unk8];
    if (e->state == 0) {
        arg0->unk2 = 0;
    } else {
        temp_a0 = arg0->unkC;
        arg0->unk2 = 1;
        if (temp_a0 >= 0) {
            temp_a1 = arg0->unkE;
            if (temp_a1 >= 0) {
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[temp_a0], temp_a1);
            } else {
                D_800B4E24_roomModels[temp_a0].areaMask = 0;
            }
        }
    }
    return 0;
}
