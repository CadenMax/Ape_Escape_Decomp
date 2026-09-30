#include "ctx.h"
#include "zako.h"

extern s16 Zako_GetGroundY_80056C78(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);

s32 Zako_MoveAboveGround_80056400(Zako *arg0, s16 arg1) {
    s16 temp;

    arg0->posX += arg0->velX;
    arg0->posZ += arg0->velZ;
    arg0->posY += arg0->velY;
    temp = Zako_GetGroundY_80056C78(arg0, 0, 0, 0) - arg1;
    if (arg0->posY >= temp) {
        arg0->posY = temp;
        return 0;
    }
    arg0->flags.w &= ~0x100;
    return 1;
}
