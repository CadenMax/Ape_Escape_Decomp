#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type10_StartAttack_801402B4(Zako *z) {
    z->state = 2;
    Obj_PlaySE_80055424(z, 0x6F);
    z->flags.w &= ~1;
    Obj_Countdown_800558AC(z, 0xA);
}
