#include "ctx.h"
#include "zako.h"

extern s32 D_80143160_type4EPartHits;
extern void ZakoAI_Type4E_EnterBlowState_8013E7EC(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type4E_EndHitReaction_8013E848(Zako *z) {
    if ((u32) (z->anim - 2) < 2U) {
        ZakoAI_Type4E_EnterBlowState_8013E7EC(z);
    } else {
        z->state = 9;
        z->anim = 9;
        z->animFrame = z->animTable[0x12];
        Obj_Countdown_800558AC(z, 0x3C);
    }

    D_80143160_type4EPartHits = 0;
}
