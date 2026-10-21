#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_SinkRiseInit_80140864(Mechanism *e) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    idx = obj->model;
    if (idx >= 0) {
        *D_800B4E24_roomModels[idx].model |= 0x2000;
    }

    obj->unk32 = obj->sizeX;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;

    if (e->unk8 == 0) {
        e->state = 0;
        e->unk6 = 0;
    } else {
        e->state = 2;
        e->unk6 = 0x1000;
    }

    return 0;
}
