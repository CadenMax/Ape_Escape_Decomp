#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_SideHazardInit_80144240(SpawnEntry *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags |= 0x8000;
    return 0;
}
