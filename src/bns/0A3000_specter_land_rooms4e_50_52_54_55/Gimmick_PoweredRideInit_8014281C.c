#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Arg;

extern Game D_800EC410_game;
extern s16 D_800AFB04_poweredRideFlag;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_PoweredRideInit_8014281C(Arg *self) {
    RoomObj *obj;
    RoomObj *switchObj;
    SpawnEntry *e;
    s32 state;
    s32 idx;

    obj = &D_800EC410_game.roomObjs[self->unk4];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e = &D_800EC410_game.spawnEntries[self->unk8];
    state = e->state;
    if (state == 1) {
        self->unk2 = 3;
        D_800AFB04_poweredRideFlag = state;
        e = &D_800EC410_game.spawnEntries[self->unk10];
        switchObj = &D_800EC410_game.roomObjs[e->roomObj];
        idx = switchObj->model;
        switchObj->flags |= 0x8000;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
    } else {
        self->unk2 = 0;
        D_800AFB04_poweredRideFlag = 0;
    }
    self->unk6 = 0;
    return 0;
}
