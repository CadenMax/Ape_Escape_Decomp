#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800E55B0_nearMonkeys[];

s32 Monkeys_NearSlotActive_80033960(s16 arg0) {
    s32 ret;
    Monkey *ptr;

    ret = 0;
    if (arg0 < 4) {
        ptr = D_800E55B0_nearMonkeys[arg0];
        if (ptr != 0) {
            ret = ptr->state == 4;
        }
    }
    return ret;
}
