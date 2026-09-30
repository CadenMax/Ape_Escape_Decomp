#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type3F_StartDash_8013F724(Zako *arg0, s32 arg1) {
    arg0->unkA8 = (s16) (arg1 * 8);
    arg0->flags.w &= 0xFFFEFFFF;
    Obj_PlaySE_80055424(arg0, 0xA8);
}
