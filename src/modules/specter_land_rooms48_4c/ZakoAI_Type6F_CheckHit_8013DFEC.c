#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type6F_Die_8013DF40(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);

s32 ZakoAI_Type6F_CheckHit_8013DFEC(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB) {
        ZakoAI_Type6F_Die_8013DF40(z);
    } else if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        ZakoAI_Type6F_Die_8013DF40(z);
        z->drops = 0x63;
    } else {
        return 0;
    }

    return 1;
}
