#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_RiseLowerInit_80141DB8(Arg *self) {
    RoomObj *obj;
    s16 idx;

    obj = D_800EC410_game.roomObjs + self->unk4;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    self->unk2 = 4;
    self->unk6 = 0;
    self->unkA = 0;
    idx = obj->model;
    if (idx >= 0) {
        *D_800B4E24_roomModels[idx].model |= 0x2000;
    }
    return 0;
}
