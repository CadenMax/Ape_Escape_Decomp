#include "ctx.h"
#include "zako.h"

extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

s16 Zako_GetGroundY_80056C78(Zako *z, s16 dx, s16 dy, s16 dz) {
    if (!((z->flags.w >> 8) & 1)) {
        z->groundY = Ground_GetHeight_80043420(z->posX + dx, z->posY + dy, z->posZ + dz);
        z->groundTilt = *(s32 *)0x1F8003FC;
        z->flags.w |= 0x100;
    }

    return z->groundY;
}
