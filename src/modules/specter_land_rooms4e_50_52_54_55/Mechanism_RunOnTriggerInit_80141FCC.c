#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts the object running (flags mode 2)
} Arg0;

extern Game D_800EC410_game;

s32 Mechanism_RunOnTriggerInit_80141FCC(Arg0 *self) {
    RoomObj *obj;
    Mechanism *e;
    s32 state;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    e = D_800EC410_game.mechanisms + self->watchEntry;
    state = e->state;
    if (state == 1) {
        self->state = state;
        obj->flags = (obj->flags & 0xFFF0) | 2;
    } else {
        self->state = 0;
        obj->flags = (obj->flags & 0xFFF0) | 1;
    }

    self->unk6 = 0;
    return 0;
}
