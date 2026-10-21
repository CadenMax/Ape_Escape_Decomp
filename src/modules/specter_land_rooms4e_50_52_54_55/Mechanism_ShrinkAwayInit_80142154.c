#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_ShrinkAwayInit_80142154(Mechanism *e) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->unk34 = obj->sizeY;
    e->unk6 = 0;

    if (e->unk14 != 0) {
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }

        obj->flags |= 0x8000;
        e->state = 2;
    } else {
        e->state = 0;
    }

    return 0;
}
