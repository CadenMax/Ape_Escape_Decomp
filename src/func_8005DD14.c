#include "ctx.h"

extern u8 D_800EC410[];

s32 func_8005DD14(void) {
    u8 x = D_800EC410[0x8134];

    if ((x != 7) && (x != 0x1C)) {
        return 1;
    }
    return 0;
}
