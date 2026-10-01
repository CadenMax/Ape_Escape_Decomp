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

s32 Gimmick_RiseInit_80142088(Actor *self) {
    RoomObj *obj;
    int mode;
    int idx;

    obj = D_800EC410_game.roomObjs + self->unk4;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    mode = self->unk14;
    if (mode == 4) {
        self->unk2 = mode;
        self->unk6 = 0;
        self->unkA = 0;
        idx = obj->model;
        if (idx >= 0) {
            *D_800B4E24_roomModels[idx].model |= 0x2000;
        }
    } else {
        self->unk2 = 1;
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
        obj->flags |= 0x8000;
    }
    return 0;
}
