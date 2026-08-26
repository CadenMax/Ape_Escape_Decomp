#include "ctx.h"

extern s32 func_80132B24(s32 arg0);

s32 func_80132B44(s16 arg0) {
    u32 i;

    i = 0;
    while (func_80132B24(2) != 0) {
        if (i > 0x89CFFU) {
            return 1;
        }
        i++;
    }
    return 0;
}
