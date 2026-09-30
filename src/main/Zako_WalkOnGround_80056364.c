#include "ctx.h"
#include "zako.h"

extern s16 Zako_GetGroundY_80056C78(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);

s16 Zako_WalkOnGround_80056364(Zako *arg0, s16 arg1) {
    s16 temp;

    temp = Zako_GetGroundY_80056C78(arg0, arg0->velX, 0, arg0->velZ);
    if (temp >= arg0->posY - arg1) {
        arg0->posY = temp;
        arg0->posX += arg0->velX;
        arg0->posZ += arg0->velZ;
        return 1;
    }
    arg0->flags.w &= ~0x100;
    return 0;
}
