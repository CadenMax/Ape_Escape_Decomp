#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct UnkArg {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // slide frame counter
    s16 watchEntry;                     // spawn entry whose state 1 starts the slide
    s16 unkA;
    u16 offsetZ;                        // z distance of the slide
} UnkArg;

extern Game D_800EC410_game;

s32 Mechanism_SlideZInit_80142FD8(UnkArg *self) {
    RoomObj *obj;
    Mechanism *trigger;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    trigger = D_800EC410_game.mechanisms + self->watchEntry;
    if (trigger->state == 1) {
        self->state = 2;
        obj->z = obj->z + self->offsetZ;
    } else {
        self->state = 0;
        self->timer = 0;
        obj->baseZ = obj->z;
    }

    return 0;
}
