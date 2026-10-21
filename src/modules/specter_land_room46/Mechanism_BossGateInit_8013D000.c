#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_BossGateInit_8013D000(Mechanism *e) {
    RoomObj *obj;
    s16 model;

    e->unk6 = 0;
    e->state = e->unk8;
    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags |= 0x8000;
    model = e->unkC;
    if (model >= 0) {
        D_800B4E24_roomModels[model].areaMask = 0;
    }

    return 0;
}
