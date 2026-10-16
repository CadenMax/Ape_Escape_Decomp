#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

// Init for the Time Station pads: a module copy of Mechanism_DefaultInit_80090FA0 (roomObj flags mode 1, state and unk6 0).
s32 TimeStation_PadInit_8013DDDC(Mechanism *spawn) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[spawn->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    spawn->state = 0;
    spawn->unk6 = 0;
    return 0;
}
