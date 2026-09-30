#include "ctx.h"

extern u32 D_800B4DD0_monkeyRand;

u32 Monkey_Rand_80032E50(void) {
    u32 temp_v0;

    temp_v0 = ((D_800B4DD0_monkeyRand * 5) + 1) & 0xFFFF;
    D_800B4DD0_monkeyRand = temp_v0;
    return temp_v0 >> 8;
}
