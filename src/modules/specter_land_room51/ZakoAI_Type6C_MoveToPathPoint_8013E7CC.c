#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsNearPathPoint_8005848C(Zako *, void *, s32, s32);

s32 ZakoAI_Type6C_MoveToPathPoint_8013E7CC(Zako *z, s32 speed) {
    s32 step;
    u16 cur;

    if ((Zako_IsNearPathPoint_8005848C(z, &z->posX, speed * 2, z->pathIdx) << 16) != 0) {
        return 1;
    }

    cur = z->unkA8;
    if (((s32) (s16) cur >> 3) < speed) {
        z->unkA8 = cur + 0x32;
    }

    step = (s32) (s16) z->unkA8 >> 3;
    z->posX += (z->velX * step) >> 12;
    z->homeY += (z->velY * step) >> 12;
    z->posZ += (z->velZ * step) >> 12;
    return 0;
}
