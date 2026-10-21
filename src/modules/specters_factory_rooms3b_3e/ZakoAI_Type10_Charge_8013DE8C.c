#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);
extern void VectorNormalSS(s16 *, s16 *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern s32 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void ZakoAI_Type10_StartReturn_8013DCD0(Zako *);

void ZakoAI_Type10_Charge_8013DE8C(Zako *e) {
    s16 *v;

    if (Zako_PopHitResult_8005830C(e, 0) == 6) {
        Obj_PlaySE_80055424(e, 0x5F);
        ZakoAI_Type10_StartReturn_8013DCD0(e);
        return;
    }

    if (e->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(e, 0x53, 0x37, 0);
    }

    if (Zako_MoveToPoint_80055738(e, e->unkBC, e->unkBE, e->unkC0, (s32) ((u16)e->unkA8 << 16) >> 19) != 0) {
        ZakoAI_Type10_StartReturn_8013DCD0(e);
    } else {
        e->dir.vx = e->velX;
        v = &e->dir.vx;
        v[1] = e->velY;
        v[2] = e->velZ;
        e->flags.w = (e->flags.w & 0xFF3FFFFF) | 0x800000;
        VectorNormalSS(v, v);
        Obj_ApplyVelocity_80055510(e);
        e->hit[0] = Zako_AddHitSphereNear_80058240(e, (s16) (e->radius + 0x32), (s16)e->posX, (s16) (e->posY - 0x1E), (s16)e->posZ, 0x401, 0x103);
    }

    if ((s16) Zako_GetGroundY_80056C78(e, 0, 0, 0) < e->posY) {
        ZakoAI_Type10_StartReturn_8013DCD0(e);
    }
}
