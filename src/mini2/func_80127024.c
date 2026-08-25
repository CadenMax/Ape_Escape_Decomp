#include "ctx.h"

extern s32 func_80127004(s32);

s32 func_80127024(void) {
    u32 i;

    i = 0;
    while (func_80127004(2) != 0) {
        if (i > 0x89CFFU) {
            return 1;
        }
        i++;
    }
    return 0;
}
