#include "ctx.h"
#include "zako.h"

extern s16 Zako_GetGroundY_80056C78(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);

s32 Zako_FallToGround_800564AC(Zako *arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v0 = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
    temp_v1 = arg0->posY + arg0->velY;
    if (temp_v1 < temp_v0) {
        arg0->posY = temp_v1;
        return 0;
    }
    arg0->posY = temp_v0;
    return 1;
}
