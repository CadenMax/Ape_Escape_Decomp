#include "ctx.h"
#include "zako.h"

extern s16 Zako_GetGroundY_80056C78(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);

s32 Zako_MoveAboveGround_80056400(Zako *z, s16 height) {
    s16 y;

    z->posX += z->velX;
    z->posZ += z->velZ;
    z->posY += z->velY;
    y = Zako_GetGroundY_80056C78(z, 0, 0, 0) - height;
    if (z->posY >= y) {
        z->posY = y;
        return 0;
    }

    z->flags.w &= ~0x100;
    return 1;
}
