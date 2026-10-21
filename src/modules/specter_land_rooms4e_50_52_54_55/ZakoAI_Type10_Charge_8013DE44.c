#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type10_StartReturn_8013DC88(Zako *);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);

void ZakoAI_Type10_Charge_8013DE44(Zako *z) {
    SVECTOR *dir;

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        Obj_PlaySE_80055424(z, 0x5F);
        ZakoAI_Type10_StartReturn_8013DC88(z);
        return;
    }

    if (z->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(z, 0x53, 0x37, 0);
    }

    if (Zako_MoveToPoint_80055738(z, z->unkBC, z->unkBE, z->unkC0, (s32) ((u16) z->unkA8 << 0x10) >> 0x13) != 0) {
        ZakoAI_Type10_StartReturn_8013DC88(z);
    } else {
        z->dir.vx = z->velX;
        dir = &z->dir;
        dir->vy = z->velY;
        dir->vz = z->velZ;
        z->flags.w = (z->flags.w & 0xFF3FFFFF) | 0x800000;
        VectorNormalSS(dir, dir);
        Obj_ApplyVelocity_80055510(z);
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, (s16) (z->radius + 0x32), (s16) z->posX, (s16) (z->posY - 0x1E), (s16) z->posZ, 0x401, 0x103);
    }

    if (Zako_GetGroundY_80056C78(z, 0, 0, 0) < z->posY) {
        ZakoAI_Type10_StartReturn_8013DC88(z);
    }
}
