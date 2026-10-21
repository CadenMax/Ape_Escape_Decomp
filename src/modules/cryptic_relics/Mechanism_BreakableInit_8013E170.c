#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_BreakableInit_8013E170(Mechanism *e) {
    RoomObj *obj;
    s16 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    if ((e->unk8 >> 8) == 0) {
        e->state = 0;
        e->unk6 = 3;
        e->unkA = 0;
        e->unk16 = 0;
    } else {
        e->state = 2;
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }

        obj->flags |= 0x8000;
    }

    return 0;
}
