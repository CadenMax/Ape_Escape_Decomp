#include "ctx.h"
#include "zako.h"

extern s16 Zako_GetGroundY_80056C78(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);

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
