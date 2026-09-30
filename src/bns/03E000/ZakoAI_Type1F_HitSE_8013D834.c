#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type1F_HitSE_8013D834(Zako *arg0) {
    if ((arg0->contact >> 28) == 0xB) {
        Obj_PlaySE_80055424(arg0, 0x15);
    }
}
