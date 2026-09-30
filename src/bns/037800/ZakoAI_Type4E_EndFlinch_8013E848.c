#include "ctx.h"
#include "zako.h"

extern s32 D_80143160_type4EPartHits;
extern void ZakoAI_Type4E_EnterBlowState_8013E7EC(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type4E_EndFlinch_8013E848(Zako *arg0) {
    if ((u32) (arg0->anim - 2) < 2U) {
        ZakoAI_Type4E_EnterBlowState_8013E7EC(arg0);
    } else {
        arg0->state = 9;
        arg0->anim = 9;
        arg0->animFrame = arg0->animTable[0x12];
        Obj_Countdown_800558AC(arg0, 0x3C);
    }
    D_80143160_type4EPartHits = 0;
}
