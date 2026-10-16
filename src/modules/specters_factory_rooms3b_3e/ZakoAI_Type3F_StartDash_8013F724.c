#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type3F_StartDash_8013F724(Zako *z, s32 speed) {
    z->unkA8 = (s16) (speed * 8);
    z->flags.w &= 0xFFFEFFFF;
    Obj_PlaySE_80055424(z, 0xA8);
}
