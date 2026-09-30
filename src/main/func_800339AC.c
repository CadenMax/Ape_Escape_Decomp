#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

s32 func_800339AC(void) {
    s32 ret;

    ret = 0;
    if ((D_800EC410.room == 0x29) || (D_800EC410.room == 0x43) || (D_800EC410.room == 0x35)) {
        ret = 1;
    }
    return ret;
}
