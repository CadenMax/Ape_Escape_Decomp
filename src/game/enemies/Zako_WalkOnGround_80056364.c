#include "ctx.h"
#include "zako.h"

extern s16 Zako_GetGroundY_80056C78(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);

s16 Zako_WalkOnGround_80056364(Zako *z, s16 maxDrop) {
    s16 groundY;

    groundY = Zako_GetGroundY_80056C78(z, z->velX, 0, z->velZ);
    if (groundY >= z->posY - maxDrop) {
        z->posY = groundY;
        z->posX += z->velX;
        z->posZ += z->velZ;
        return 1;
    }

    z->flags.w &= ~0x100;
    return 0;
}
