#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern void ZakoAI_Type13_StartReturn_8013FFD4(Zako *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s32, s32, s32);

void ZakoAI_Type13_Dive_80140160(Zako *arg0) {
    Vec3s *dst;

    if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        Obj_PlaySE_80055424(arg0, 0x5F);
        ZakoAI_Type13_StartReturn_8013FFD4(arg0);
        return;
    }
    if (arg0->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(arg0, 0x53, 0x37, 0);
    }
    if (Zako_MoveToPoint_80055738(arg0, arg0->unkBC, arg0->unkBE, arg0->unkC0, (s32) ((s16) arg0->unkA8) >> 3) != 0) {
        ZakoAI_Type13_StartReturn_8013FFD4(arg0);
        return;
    }
    dst = (Vec3s *) &arg0->dir;
    dst->x = arg0->velX;
    dst->y = arg0->velY;
    dst->z = arg0->velZ;
    arg0->flags.w = (arg0->flags.w & 0xFF3FFFFF) | 0x800000;
    Obj_ApplyVelocity_80055510(arg0);
    arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, (s16) (arg0->radius + 0x32), arg0->posX, (s16) (arg0->posY - 0x1E), (s16) arg0->posZ, 1, 0x103);
}
