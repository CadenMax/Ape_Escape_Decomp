#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

s32 func_8004A960(void) {
    s32 ret;
    u32 tmp;

    ret = 0;
    if (D_800EC410.unk8158 == 2) {
        tmp = D_800EC410.room - 0x48;
        ret = tmp < 5U;
    }
    return ret;
}
