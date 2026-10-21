#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800E55B0_nearMonkeys[];

s32 Monkeys_NearSlotActive_80033960(s16 slot) {
    s32 ret;
    Monkey *m;

    ret = 0;

    if (slot < 4) {
        m = D_800E55B0_nearMonkeys[slot];
        if (m != 0) {
            ret = m->state == 4;
        }
    }

    return ret;
}
