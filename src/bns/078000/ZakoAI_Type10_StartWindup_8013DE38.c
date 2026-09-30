#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type10_StartWindup_8013DE38(Zako *arg0) {
    arg0->state = 2;
    Obj_PlaySE_80055424(arg0, 0x6F);
    arg0->flags.w &= ~1;
    Obj_Countdown_800558AC(arg0, 0xA);
}
