#include "ctx.h"

extern char D_800BEF60[];

s32 func_800724B4(void) {
    s32 var_v1;
    char *var_v0;
    char *base;

    var_v1 = 0xF;
    base = D_800BEF60;
    __asm__("" : "=r"(base) : "0"(base));
    var_v0 = base + 0xB4;
    do {
        *(s16 *)(var_v0 + 8) = 0;
        var_v1 -= 1;
        var_v0 -= 0xC;
    } while (var_v1 >= 0);
    return -1;
}
