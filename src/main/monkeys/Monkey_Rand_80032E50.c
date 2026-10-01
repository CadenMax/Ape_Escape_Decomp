#include "ctx.h"

extern u32 D_800B4DD0_monkeyRand;

u32 Monkey_Rand_80032E50(void) {
    u32 seed;

    seed = ((D_800B4DD0_monkeyRand * 5) + 1) & 0xFFFF;
    D_800B4DD0_monkeyRand = seed;
    return seed >> 8;
}
