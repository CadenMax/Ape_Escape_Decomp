#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type0A_Bob_8013DAD8(Zako *);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void ZakoAI_Type0A_StartDecelerate_8013DB6C(Zako *);

s32 ZakoAI_Type0A_CheckStopMove_8013DCF8(Zako *z, s32 radius) {
    s32 dx;
    s32 dz;
    s32 hit;
    s32 ret;

    ret = 0;

    if (z->pathLen != 0) {
        dx = z->unkBC - z->posX;
        dz = z->unkC0 - z->posZ;
        hit = ((dx * dx) + (dz * dz)) < (radius * radius);
    } else {
        ZakoAI_Type0A_Bob_8013DAD8(z);
        hit = Zako_IsOutsideArea_80055390(z, 0);
    }

    if (hit != 0) {
        ZakoAI_Type0A_StartDecelerate_8013DB6C(z);
        ret = 1;
    }

    return ret;
}
