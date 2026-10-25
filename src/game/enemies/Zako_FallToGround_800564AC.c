#include "ctx.h"
#include "zako.h"

extern s16 Zako_GetGroundY_80056C78(Zako *z, s16 dx, s16 dy, s16 dz);

s32 Zako_FallToGround_800564AC(Zako *z) {
    s32 groundY;
    s32 y;

    groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
    y = z->posY + z->velY;
    if (y < groundY) {
        z->posY = y;
        return 0;
    }

    z->posY = groundY;
    return 1;
}
