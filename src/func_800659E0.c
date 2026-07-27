#include "ctx.h"

extern u32 D_800EC2F0;

s32 func_800659E0(void) {
    s32 var_a0;
    u32 var_v0;

    var_a0 = 0;
    if (((u32) D_800EC2F0 >> 0x1C) == 0xA) {
        var_v0 = D_800EC2F0 & 0xFF;
        var_v0 = var_v0 ^ 0x3B;
        var_a0 = var_v0 < 1;
    }
    return var_a0;
}
