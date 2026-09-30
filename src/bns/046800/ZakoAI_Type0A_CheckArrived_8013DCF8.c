#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type0A_Bob_8013DAD8(Zako *);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void ZakoAI_Type0A_StartDecelerate_8013DB6C(Zako *);

s32 ZakoAI_Type0A_CheckArrived_8013DCF8(Zako *arg0, s32 arg1) {
    s32 dx;
    s32 dz;
    s32 hit;
    s32 ret;

    ret = 0;
    if (arg0->pathLen != 0) {
        dx = arg0->unkBC - arg0->posX;
        dz = arg0->unkC0 - arg0->posZ;
        hit = ((dx * dx) + (dz * dz)) < (arg1 * arg1);
    } else {
        ZakoAI_Type0A_Bob_8013DAD8(arg0);
        hit = Zako_IsOutsideArea_80055390(arg0, 0);
    }
    if (hit != 0) {
        ZakoAI_Type0A_StartDecelerate_8013DB6C(arg0);
        ret = 1;
    }
    return ret;
}
