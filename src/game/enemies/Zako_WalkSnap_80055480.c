#include "ctx.h"
#include "zako.h"

extern s16 Zako_GetGroundY_80056C78(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);

void Zako_WalkSnap_80055480(Zako *z) {
    s16 groundY;

    groundY = Zako_GetGroundY_80056C78(z, z->velX, 0, z->velZ);
    if (groundY >= (z->posY - 0x40)) {
        z->posX += z->velX;
        z->posZ += z->velZ;
    } else {
        z->flags.w &= ~0x100;
    }

    z->posY = groundY;
}
