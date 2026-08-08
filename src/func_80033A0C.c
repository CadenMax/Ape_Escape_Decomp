#include "ctx.h"

extern u16 D_800EC410[];

s32 func_80033A0C(void) {
    s32 ret;

    ret = 0;
    if ((D_800EC410[0x4095] == 3) || (D_800EC410[0x4095] == 6) || (D_800EC410[0x4095] == 8) || (D_800EC410[0x4097] == 0x46)) {
        ret = 1;
    }
    return ret;
}
