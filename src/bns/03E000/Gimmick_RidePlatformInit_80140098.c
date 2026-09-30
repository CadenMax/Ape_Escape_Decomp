#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_RidePlatformInit_80140098(SpawnEntry *arg0) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    e->flags = (u16)((e->flags & 0xFFF0) | 1);
    arg0->unk6 = 0;
    arg0->state = 0;
    return 0;
}
