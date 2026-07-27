#include "ctx.h"

extern s32 D_800B8DC0[];

void func_800509C4(void) {
    char *var_v0;
    s32 var_v1;

    var_v1 = 7;
    var_v0 = (char *) D_800B8DC0;
    __asm__("" : "=r"(var_v0) : "0"(var_v0));
    var_v0 = var_v0 + 0x1C;
    do {
        *(s32 *)var_v0 = 0;
        var_v1 -= 1;
        var_v0 -= 4;
    } while (var_v1 >= 0);
}
