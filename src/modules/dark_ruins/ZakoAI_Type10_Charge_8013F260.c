#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void ZakoAI_Type10_StartReturn_8013F0A0(Zako *);

void ZakoAI_Type10_Charge_8013F260(Zako *actor) {
    s16 *ptr;

    if (Zako_PopHitResult_8005830C(actor, 0) == 6) {
        Obj_PlaySE_80055424(actor, 0x5F);
        ZakoAI_Type10_StartReturn_8013F0A0(actor);
        return;
    }

    if (actor->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(actor, 0x53, 0x37, 0);
    }

    if (Zako_MoveToPoint_80055738(actor, actor->unkBC, actor->unkBE, actor->unkC0, (s32)((s16)actor->unkA8) >> 3) != 0) {
        ZakoAI_Type10_StartReturn_8013F0A0(actor);
        return;
    }

    ptr = &actor->dir.vx;
    actor->dir.vx = actor->velX;
    ptr[1] = actor->velY;
    ptr[2] = actor->velZ;
    actor->flags.w = (actor->flags.w & 0xFF3FFFFF) | 0x800000;
    Obj_ApplyVelocity_80055510(actor);
    actor->hit[0] = Zako_AddHitSphereNear_80058240(actor, (s16)(actor->radius + 0x32), (s16)actor->posX, (s16)(actor->posY - 0x1E), (s16)actor->posZ, 1, 0x103);
}
