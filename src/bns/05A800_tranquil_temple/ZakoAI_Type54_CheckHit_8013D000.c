#include "ctx.h"
#include "zako.h"

extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type54_CheckHit_8013D000(Zako *z) {
    if ((z->contact >> 28) == 0xB) {
        Zako_SetStateAnim_80056E70(z, 2, 1);
        Obj_PlaySE_80055424(z, 0xAC);
    }
}
