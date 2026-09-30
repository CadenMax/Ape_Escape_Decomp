#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

// Gimmick-shaped init (SpawnEntry *, returns 0). Sets the roomObj flag 0x8000 (collision off), then state 0 and unk6 0. No pointer to it was found in the module or the main EXE.
s32 func_8014277C(SpawnEntry *arg0) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    e->flags |= 0x8000;
    arg0->state = 0;
    arg0->unk6 = 0;
    return 0;
}
