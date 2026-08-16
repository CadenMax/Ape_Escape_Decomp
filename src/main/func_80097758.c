#include "ctx.h"

extern u16 D_800EC410[];

s32 func_80097758(void) {
    if ((D_800EC410[0x4094] == 0x13) || (D_800EC410[0x4095] == 3)) {
        return 1;
    }
    return 0;
}
