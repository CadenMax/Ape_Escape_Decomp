#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_FallingFloorInit_80140CF8(SpawnEntry *arg0) {
    RoomObj *e = &D_800EC410_game.roomObjs[arg0->roomObj];

    e->flags = (e->flags & 0xFFF0) | 1;
    e->baseY = e->y;
    arg0->state = 0;
    arg0->unk6 = 0;
    arg0->unk14 = 0;
    return 0;
}
