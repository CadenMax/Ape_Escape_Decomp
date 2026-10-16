#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Mechanism_TriggerLiftInit_80143DE8(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    e->state = 0;
    e->unk6 = 0;
    e->unk10 = obj->x;
    e->unk12 = obj->y;
    e->unk14 = obj->z;
    e->unk16 = -1;
    obj->baseY = obj->y;
    return 0;
}
