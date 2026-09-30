#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, int);
extern void ZakoAI_Type3F_EffectPair_8013EC78(Zako *, s16, s16, int, int);

void ZakoAI_Type3F_SideEffectAnim_8013ED7C(Zako *arg0) {
    s16 temp;

    temp = arg0->animFrame - arg0->animTable[arg0->anim * 2];
    if (temp < 5) {
        if (temp == 1) {
            Obj_PlaySE_80055424(arg0, 0x82);
        }
        ZakoAI_Type3F_EffectPair_8013EC78(arg0, (s16)((temp * 0x32) + 0x104), (s16)(0x190 - (temp * 0xA)), -0x14, 5);
    }
}
