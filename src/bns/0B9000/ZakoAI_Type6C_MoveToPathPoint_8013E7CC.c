#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsNearPathPoint_8005848C(Zako *, void *, s32, s32);

s32 ZakoAI_Type6C_MoveToPathPoint_8013E7CC(Zako *arg0, s32 arg1) {
    s32 temp;
    u16 val;

    if ((Zako_IsNearPathPoint_8005848C(arg0, &arg0->posX, arg1 * 2, arg0->pathIdx) << 16) != 0) {
        return 1;
    }

    val = arg0->unkA8;
    if (((s32) (s16) val >> 3) < arg1) {
        arg0->unkA8 = val + 0x32;
    }
    temp = (s32) (s16) arg0->unkA8 >> 3;
    arg0->posX += (arg0->velX * temp) >> 12;
    arg0->homeY += (arg0->velY * temp) >> 12;
    arg0->posZ += (arg0->velZ * temp) >> 12;
    return 0;
}
