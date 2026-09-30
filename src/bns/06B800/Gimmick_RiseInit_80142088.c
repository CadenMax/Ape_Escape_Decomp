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
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Actor;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_RiseInit_80142088(Actor *arg0) {
    RoomObj *e;
    int temp;
    int idx;

    e = D_800EC410_game.roomObjs + arg0->unk4;
    e->baseX = e->x;
    e->baseY = e->y;
    e->baseZ = e->z;
    temp = arg0->unk14;
    if (temp == 4) {
        arg0->unk2 = temp;
        arg0->unk6 = 0;
        arg0->unkA = 0;
        idx = e->model;
        if (idx >= 0) {
            *D_800B4E24_roomModels[idx].model |= 0x2000;
        }
    } else {
        arg0->unk2 = 1;
        idx = e->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
        e->flags |= 0x8000;
    }
    return 0;
}
