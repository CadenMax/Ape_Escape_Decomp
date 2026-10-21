#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_ProximityRiseInit_801422FC(Mechanism *e) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;

    if (e->unkA == 0) {
        e->state = 0;
        e->unk6 = 0;
        e->unk8 = 0;
        idx = obj->model;
        if (idx >= 0) {
            *D_800B4E24_roomModels[idx].model |= 0x2000;
        }

        e->unkE = obj->sizeX * 2;
        e->unk10 = obj->sizeZ + 0x200;
    } else {
        e->state = 6;
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }

        obj->flags |= 0x8000;
    }

    return 0;
}
