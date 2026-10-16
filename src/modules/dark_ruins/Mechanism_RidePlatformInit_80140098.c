#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Mechanism_RidePlatformInit_80140098(Mechanism *g) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[g->roomObj];
    e->flags = (u16)((e->flags & 0xFFF0) | 1);
    g->unk6 = 0;
    g->state = 0;
    return 0;
}
