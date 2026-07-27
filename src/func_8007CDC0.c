#include "ctx.h"

extern s32 D_800F52B0[];

void func_8007CDC0(void) {
    s32 *var_v0;
    s32 var_v1;
    char *base;

    var_v1 = 0x1F;
    base = (char *)D_800F52B0;
    __asm__("" : "=r"(base) : "0"(base));
    var_v0 = (s32 *)(base + 0x7C);
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0--;
    } while (var_v1 >= 0);
}
