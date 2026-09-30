#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

s32 func_80033A0C(void) {
    s32 ret;

    ret = 0;
    if ((D_800EC410.stageKind == 3) || (D_800EC410.stageKind == 6) || (D_800EC410.stageKind == 8) || (D_800EC410.room == 0x46)) {
        ret = 1;
    }
    return ret;
}
