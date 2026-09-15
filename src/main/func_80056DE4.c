#include "ctx.h"

typedef struct {
    u8 pad0[0xA8];
    s16 unkA8;
    u8 padAA[0x36];
    u32 unkE0;
} Actor;

s32 func_80056DE4(Actor *arg0, s16 arg1, s32 arg2, s32 arg3) {
    if (!((arg0->unkE0 >> 16) & 1)) {
        arg0->unkA8 += arg3;
        if (arg0->unkA8 <= 0) {
            arg0->unkE0 |= 0x10000;
            return 1;
        }
    } else {
        arg0->unkA8 += arg2;
        if (arg0->unkA8 > arg1 * 8) {
            arg0->unkA8 = arg1 << 3;
            arg0->unkE0 &= ~0x10000;
        }
    }
    return 0;
}
