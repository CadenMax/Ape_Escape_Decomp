#include "ctx.h"

extern s32 func_800A1458(s32);

s32 func_800A1478(void) {
    u32 i;

    i = 0;
    while (func_800A1458(2) != 0) {
        if (i > 0x89CFFU) {
            return 1;
        }
        i++;
    }
    return 0;
}
