#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Mechanism_DelayedMoverUpdate_80141090(Mechanism *);
extern void Mechanism_MoverPathStep_80141134(RoomObj *);

s32 Mechanism_DelayedMoverInit_80140F9C(Mechanism *e) {
    RoomObj *obj;
    s32 i;
    s16 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    model = e->unkC;
    e->state = 0;
    e->unk6 = 0;
    obj->model = model;
    if (model >= 0) {
        D_800B4E24_roomModels[model].areaMask = 0;
    }

    for (i = 0; i < e->unkA; i++) {
        Mechanism_DelayedMoverUpdate_80141090(e);

        if ((obj->flags & 0xF) != 1) {
            Mechanism_MoverPathStep_80141134(obj);
        }
    }

    return 0;
}
