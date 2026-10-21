#include "ctx.h"
#include "zako.h"


extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type10_StartReturn_801413F8(Zako *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type10_Charge_801415B8(Zako *z) {
    s16 *dir;

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        Obj_PlaySE_80055424(z, 0x5F);
        ZakoAI_Type10_StartReturn_801413F8(z);
        return;
    }

    if (z->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(z, 0x53, 0x37, 0);
    }

    if (Zako_MoveToPoint_80055738(z, z->unkBC, z->unkBE, z->unkC0, (s16)z->unkA8 >> 3) != 0) {
        ZakoAI_Type10_StartReturn_801413F8(z);
        return;
    }

    dir = &z->dir.vx;
    dir[0] = z->velX;
    dir[1] = z->velY;
    dir[2] = z->velZ;
    z->flags.w = (z->flags.w & 0xFF3FFFFF) | 0x800000;
    Obj_ApplyVelocity_80055510(z);
    z->hit[0] = Zako_AddHitSphereNear_80058240(z, (s16)(z->radius + 0x32), (s16)z->posX, (s16)(z->posY - 0x1E), (s16)z->posZ, 1, 0x103);
}
