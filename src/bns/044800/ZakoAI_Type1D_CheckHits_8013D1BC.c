#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void ZakoAI_Type1D_EnterHitState_8013D168(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s32, s32, s32);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

void ZakoAI_Type1D_CheckHits_8013D1BC(Zako *arg0) {
    s32 temp;

    if (arg0->state == 6) {
        return;
    }
    if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        ZakoAI_Type1D_EnterHitState_8013D168(arg0);
    }
    temp = arg0->state;
    if (temp != 0) {
        if (temp >= 3) {
            if (temp >= 6) {
                goto normal;
            }
            goto other;
        } else {
            arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0x64, (s16)arg0->posX, (s16)arg0->posY, (s16)arg0->posZ, arg0->attack, arg0->collFlags);
        }
    }
normal:
    if ((arg0->contact >> 28) == 0xB) {
        Obj_PlaySE_80055424(arg0, 0x67);
        Zako_SpawnDeflectSparks_8005746C(arg0, 0, 0, 0);
        ZakoAI_Type1D_EnterHitState_8013D168(arg0);
    }
    return;
other:
    if (((arg0->contact >> 28) == 0xB) && ((arg0->flags.b[0] >> 7) == 0)) {
        Zako_TakeHit_80052600(arg0);
        Zako_PlayHitFX_80052884(arg0);
    }
}
