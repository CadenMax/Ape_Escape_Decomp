#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 sets D_800AFB02_barrierFlag
} Obj;

extern Game D_800EC410_game;
extern s16 D_800AFB02_barrierFlag;

s32 Mechanism_BarrierFlagInit_801423C8(Obj *self) {
    s32 st;
    Mechanism *e;

    e = (Mechanism *)((u32)D_800EC410_game.mechanisms + self->watchEntry * sizeof(Mechanism));
    st = e->state;
    if (st == 1) {
        self->state = st;
        D_800AFB02_barrierFlag = st;
    } else {
        self->state = 0;
        D_800AFB02_barrierFlag = 0;
    }

    self->unk6 = 0;
    return 0;
}
