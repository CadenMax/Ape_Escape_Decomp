#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

// true in stage sub-mode 2 (Game.unk8158) in rooms 0x48-0x4C; then the follow camera runs overlay func_8013D000 and Camera_Select refuses the look camera
s32 func_8004A960(void) {
    s32 ret;
    u32 tmp;

    ret = 0;
    if (D_800EC410.playerMode == 2) {
        tmp = D_800EC410.room - 0x48;
        ret = tmp < 5U;
    }
    return ret;
}
