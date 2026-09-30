#include "ctx.h"
#include "zako.h"

extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

s16 Zako_GetGroundY_80056C78(Zako *arg0, s16 arg1, s16 arg2, s16 arg3) {
    if (!((arg0->flags.w >> 8) & 1)) {
        arg0->groundY = Ground_GetHeight_80043420(arg0->posX + arg1, arg0->posY + arg2, arg0->posZ + arg3);
        arg0->groundTilt = *(s32 *)0x1F8003FC;
        arg0->flags.w |= 0x100;
    }
    return arg0->groundY;
}
