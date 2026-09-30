#include "ctx.h"
#include "zako.h"

extern void Zako_EnableCollision_80051DEC(void);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type39_BodyHitSphere_8013F37C(Zako *arg0) {
    if (arg0->unk8F != 0) {
        arg0->unk8F--;
        if (arg0->unk8F == 0) {
            Zako_EnableCollision_80051DEC();
        }
        return;
    }
    if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        Obj_PlaySE_80055424(arg0, 0x1C);
        arg0->unk8F = 0x1E;
        Zako_DisableCollision_80051E54(arg0);
        arg0->countdown = 0;
        return;
    }
    if (arg0->anim == 1) {
        arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0xC8, (s16)arg0->posX, (s16)(arg0->posY - 0xA0), (s16)arg0->posZ, 0xA01, 0x101);
    }
}
