#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void ZakoAI_Type1D_EnterHitState_8013E3A0(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s32, s32, s32);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

void ZakoAI_Type1D_CheckHits_8013E3F4(Zako *z) {
    s32 state;

    if (z->state == 6) {
        return;
    }

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        ZakoAI_Type1D_EnterHitState_8013E3A0(z);
    }

    state = z->state;
    switch (state) {
    case 1:
    case 2:
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 100, (s16)z->posX, (s16)z->posY, (s16)z->posZ, z->attack, z->collFlags);
        // fall through
    default:
        if ((z->contact >> 28) == 0xB) {
            Obj_PlaySE_80055424(z, 0x67);
            Zako_SpawnDeflectSparks_8005746C(z, 0, 0, 0);
            ZakoAI_Type1D_EnterHitState_8013E3A0(z);
        }
        break;
    case 3:
    case 4:
    case 5:
        if ((z->contact >> 28) == 0xB) {
            if ((z->flags.b[0] >> 7) == 0) {
                Zako_TakeHit_80052600(z);
                Zako_PlayHitEffect_80052884(z);
            }
        }
        break;
    }
}
