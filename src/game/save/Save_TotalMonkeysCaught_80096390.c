#include "ctx.h"

extern u8 D_800DFD58_stageMonkeysCaught[];

s32 Save_TotalMonkeysCaught_80096390(u8 *counts) {
    s32 sum;
    s32 i;
    u8 *p;

    p = counts;
    if (p == 0) {
        p = D_800DFD58_stageMonkeysCaught;
    }

    i = sum = 0;
    for (; i < 0x19; i++) {
        sum += p[i];
    }

    return sum;
}
