#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_SideHazardInit_80144240(SpawnEntry *arg0) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    e->flags |= 0x8000;
    return 0;
}
