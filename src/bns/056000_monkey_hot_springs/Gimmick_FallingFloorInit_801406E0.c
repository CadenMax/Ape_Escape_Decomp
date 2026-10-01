#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_FallingFloorInit_801406E0(SpawnEntry *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    obj->baseY = obj->y;
    e->state = 0;
    e->unk6 = 0;
    return 0;
}
