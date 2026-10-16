#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Mechanism_StartLinked_8014173C(s16 idx, s16 state) {
    Mechanism *e;
    RoomObj *obj;

    e = &D_800EC410_game.mechanisms[idx];
    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 2;
    e->state = state;
    e->unk12 = obj->x;
    e->unk14 = obj->y;
    e->unk16 = obj->z;
    return 0;
}
