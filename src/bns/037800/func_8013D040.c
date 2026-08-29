#include "ctx.h"

extern s16 D_800E53E0[];

s32 func_8013D040(void) {
    if ((D_800E53E0[0xDE] >= 0x641) || (D_800E53E0[0xDF] >= 0x641)) {
        return 1;
    }
    return 0;
}
