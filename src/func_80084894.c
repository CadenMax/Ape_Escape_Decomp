#include "ctx.h"

extern s32 D_800BF378[];

void func_80084894(void) {
    s8 *base;
    s32 *var_v0;
    s32 var_v1;

    var_v1 = 7;
    base = (s8 *) D_800BF378;
    __asm__("" : "=r"(base) : "0"(base));
    var_v0 = (s32 *) (base + 0x1C);
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 -= 1;
    } while (var_v1 >= 0);
}
