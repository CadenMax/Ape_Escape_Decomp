#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

// Shaped like a mechanism init (takes a Mechanism *, returns 0). Sets the roomObj flag 0x8000 (collision off), then state 0 and unk6 0. No pointer to it was found in the module or the main EXE.
s32 Unused_MechanismSetFlag8000_8014277C(Mechanism *spawn) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[spawn->roomObj];
    obj->flags |= 0x8000;
    spawn->state = 0;
    spawn->unk6 = 0;
    return 0;
}
