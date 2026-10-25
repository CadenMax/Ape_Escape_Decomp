#include "ctx.h"
#include "zako.h"

extern s16 Zako_GetGroundY_80056C78(Zako *z, s16 dx, s16 dy, s16 dz);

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
