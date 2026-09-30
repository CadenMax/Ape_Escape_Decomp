#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type10_StartReturn_8013DC88(Zako *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);

void ZakoAI_Type10_Dive_8013DE44(Zako *arg0) {
    SVECTOR *vec;

    if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        Obj_PlaySE_80055424(arg0, 0x5F);
        ZakoAI_Type10_StartReturn_8013DC88(arg0);
        return;
    }
    if (arg0->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(arg0, 0x53, 0x37, 0);
    }
    if (Zako_MoveToPoint_80055738(arg0, arg0->unkBC, arg0->unkBE, arg0->unkC0, (s32) ((u16) arg0->unkA8 << 0x10) >> 0x13) != 0) {
        ZakoAI_Type10_StartReturn_8013DC88(arg0);
    } else {
        arg0->dir.vx = arg0->velX;
        vec = &arg0->dir;
        vec->vy = arg0->velY;
        vec->vz = arg0->velZ;
        arg0->flags.w = (arg0->flags.w & 0xFF3FFFFF) | 0x800000;
        func_80030200(vec, vec);
        Obj_ApplyVelocity_80055510(arg0);
        arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, (s16) (arg0->radius + 0x32), (s16) arg0->posX, (s16) (arg0->posY - 0x1E), (s16) arg0->posZ, 0x401, 0x103);
    }
    if (Zako_GetGroundY_80056C78(arg0, 0, 0, 0) < arg0->posY) {
        ZakoAI_Type10_StartReturn_8013DC88(arg0);
    }
}
