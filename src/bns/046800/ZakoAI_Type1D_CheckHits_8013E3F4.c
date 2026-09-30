#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void ZakoAI_Type1D_EnterHitState_8013E3A0(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s32, s32, s32);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

void ZakoAI_Type1D_CheckHits_8013E3F4(Zako *arg0) {
    s32 v1;

    if (arg0->state == 6) {
        return;
    }
    if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        ZakoAI_Type1D_EnterHitState_8013E3A0(arg0);
    }
    v1 = arg0->state;
    if (v1 != 0) {
        if (v1 >= 3) {
            if (v1 >= 6) {
                goto block_8;
            }
            goto block_9;
        }
        arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 100, (s16)arg0->posX, (s16)arg0->posY, (s16)arg0->posZ, arg0->attack, arg0->collFlags);
    }
block_8:
    if ((arg0->contact >> 28) == 0xB) {
        Obj_PlaySE_80055424(arg0, 0x67);
        Zako_SpawnDeflectSparks_8005746C(arg0, 0, 0, 0);
        ZakoAI_Type1D_EnterHitState_8013E3A0(arg0);
    }
    return;
block_9:
    if ((arg0->contact >> 28) == 0xB) {
        if ((arg0->flags.b[0] >> 7) == 0) {
            Zako_TakeHit_80052600(arg0);
            Zako_PlayHitFX_80052884(arg0);
        }
    }
}
