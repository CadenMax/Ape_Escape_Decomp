#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_GrowOnStepInit_80141C3C(Mechanism *e) {
    RoomObj *obj;
    int idx;
    unsigned short sizeY;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    sizeY = obj->sizeY;
    idx = obj->model;
    obj->baseY = sizeY;

    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0;
    }

    e->unkE = -1;
    e->state = 0;
    e->unk6 = 0;
    e->unk12 = 0;
    e->unk14 = 0;
    e->unk16 = 0;
    return 0;
}
