#include "ctx.h"

extern u32 D_800B4DD0;

u32 Monkey_Rand_80032E50(void) {
    u32 temp_v0;

    temp_v0 = ((D_800B4DD0 * 5) + 1) & 0xFFFF;
    D_800B4DD0 = temp_v0;
    return temp_v0 >> 8;
}
