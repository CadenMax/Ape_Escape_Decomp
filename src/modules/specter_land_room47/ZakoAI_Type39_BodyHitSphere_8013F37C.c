#include "ctx.h"
#include "zako.h"

extern void Zako_EnableCollision_80051DEC(void);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type39_BodyHitSphere_8013F37C(Zako *z) {
    if (z->unk8F != 0) {
        z->unk8F--;
        if (z->unk8F == 0) {
            Zako_EnableCollision_80051DEC();
        }

        return;
    }

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        Obj_PlaySE_80055424(z, 0x1C);
        z->unk8F = 0x1E;
        Zako_DisableCollision_80051E54(z);
        z->countdown = 0;
        return;
    }

    if (z->anim == 1) {
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xC8, (s16)z->posX, (s16)(z->posY - 0xA0), (s16)z->posZ, 0xA01, 0x101);
    }
}
