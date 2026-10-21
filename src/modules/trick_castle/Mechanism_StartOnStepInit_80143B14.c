#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state: 0 waiting for Spike, 1 running
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 startRunning;                   // 1 = start in object mode 2 (running) with state 1; else mode 1 (links only), state 0 until Spike stands on it
} Arg;

extern Game D_800EC410_game;

s32 Mechanism_StartOnStepInit_80143B14(Arg *self) {
    RoomObj *obj;
    s32 startOn;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    startOn = self->startRunning;
    if (startOn == 1) {
        obj->flags = (obj->flags & 0xFFF0) | 2;
        self->state = startOn;
    } else {
        obj->flags = (obj->flags & 0xFFF0) | 1;
        self->state = 0;
    }

    return 0;
}
