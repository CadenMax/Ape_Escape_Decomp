#include "ctx.h"
#include "zako.h"

s32 func_80056DE4(Zako *arg0, s16 arg1, s32 arg2, s32 arg3) {
    if (!((arg0->flags.w >> 16) & 1)) {
        arg0->unkA8 += arg3;
        if (arg0->unkA8 <= 0) {
            arg0->flags.w |= 0x10000;
            return 1;
        }
    } else {
        arg0->unkA8 += arg2;
        if (arg0->unkA8 > arg1 * 8) {
            arg0->unkA8 = arg1 << 3;
            arg0->flags.w &= ~0x10000;
        }
    }
    return 0;
}
