#include "ctx.h"
#include "zako.h"

extern void Zako_EnableCollision_80051DEC(void);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type56_BodyHitSphere_8013EAD4(Zako *arg0) {
    u8 temp;

    temp = arg0->unk8F;
    if (temp != 0) {
        arg0->unk8F = temp - 1;
        if (arg0->unk8F == 0) {
            Zako_EnableCollision_80051DEC();
        }
        return;
    }
    if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        Obj_PlaySE_80055424(arg0, 0x1C);
        arg0->unk8F = 0x1E;
        arg0->state = 7;
        arg0->turnSpeed = 0x38;
        arg0->countdown = 0x14;
        Zako_DisableCollision_80051E54(arg0);
        return;
    }
    if ((u32) (arg0->state - 6) < 2U) {
        arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0x10E, (s16)arg0->posX, (s16) (arg0->posY - 0xA0), (s16)arg0->posZ, 1, 0x203);
    }
}
