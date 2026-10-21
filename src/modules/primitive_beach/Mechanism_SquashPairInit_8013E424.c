#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_SquashPairInit_8013E424(Mechanism *e) {
    RoomObj *p1;
    RoomObj *p2;
    s16 model;

    p1 = &D_800EC410_game.roomObjs[e->roomObj];
    p1->baseY = p1->sizeY;
    p2 = &D_800EC410_game.roomObjs[e->unkA];
    p2->baseY = p2->sizeY;
    model = p1->model;
    if (model >= 0) {
        *D_800B4E24_roomModels[model].model |= 0x2000;
    }

    if (e->unk14 == 0) {
        e->state = 0;
        e->unk6 = 0;
    } else {
        e->state = 4;
        e->unk6 = 0;
        model = p1->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].frame = 0x2000;
        }

        p1->sizeY = 0;
        p1->flags |= 0x8000;
        p2->sizeY = 0;
        p2->flags |= 0x8000;
    }

    return 0;
}
