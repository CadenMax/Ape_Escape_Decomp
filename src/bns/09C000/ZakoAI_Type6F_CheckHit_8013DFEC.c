#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type6F_Die_8013DF40(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);

s32 ZakoAI_Type6F_CheckHit_8013DFEC(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 0xB) {
        ZakoAI_Type6F_Die_8013DF40(arg0);
    } else if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        ZakoAI_Type6F_Die_8013DF40(arg0);
        arg0->drops = 0x63;
    } else {
        return 0;
    }
    return 1;
}
