#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Mechanism_FallingFloorInit_80140CF8(Mechanism *g) {
    RoomObj *e = &D_800EC410_game.roomObjs[g->roomObj];

    e->flags = (e->flags & 0xFFF0) | 1;
    e->baseY = e->y;
    g->state = 0;
    g->unk6 = 0;
    g->unk14 = 0;
    return 0;
}
