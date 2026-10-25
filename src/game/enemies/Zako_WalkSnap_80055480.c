#include "ctx.h"
#include "zako.h"

extern s16 Zako_GetGroundY_80056C78(Zako *z, s16 dx, s16 dy, s16 dz);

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
