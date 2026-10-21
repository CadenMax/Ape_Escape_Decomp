#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts event camera 3
} Obj;

extern Game D_800EC410_game;

s32 Mechanism_CamOnTriggerInit_8013EF2C(Obj *g) {
    Mechanism *e;
    s32 state;

    e = D_800EC410_game.mechanisms + g->watchEntry;
    state = e->state;
    if (state == 1) {
        g->state = state;
    } else {
        g->state = 0;
    }

    return 0;
}
