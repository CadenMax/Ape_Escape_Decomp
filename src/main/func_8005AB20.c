#include "ctx.h"

extern u16 D_800EC410[];

s32 func_8005AB20(void) {
    u16 v = D_800EC410[0x4097];

    if (v == 0x44) {
        return 1;
    }
    if (v == 0x53) {
        return 2;
    }
    if (v == 0x56) {
        return 3;
    }
    if (v == 0x46) {
        return 4;
    }
    if (v == 0x57) {
        return 5;
    }
    return 0;
}
