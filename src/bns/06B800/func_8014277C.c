#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410;

s32 func_8014277C(SpawnEntry *arg0) {
    RoomObj *e;

    e = &D_800EC410.roomObjs[arg0->roomObj];
    e->flags |= 0x8000;
    arg0->state = 0;
    arg0->unk6 = 0;
    return 0;
}
