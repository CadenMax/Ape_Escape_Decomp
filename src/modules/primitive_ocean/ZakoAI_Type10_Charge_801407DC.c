#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type10_StartReturn_8014061C(Zako *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s32, s32, s32);

void ZakoAI_Type10_Charge_801407DC(Zako *entity) {
    s16 *dst;

    if (Zako_PopHitResult_8005830C(entity, 0) == 6) {
        Obj_PlaySE_80055424(entity, 0x5F);
        ZakoAI_Type10_StartReturn_8014061C(entity);
        return;
    }

    if (entity->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(entity, 0x53, 0x37, 0);
    }

    if (Zako_MoveToPoint_80055738(entity, entity->unkBC, entity->unkBE, entity->unkC0,
                      (s32)((u16)entity->unkA8 << 16) >> 19) != 0) {
        ZakoAI_Type10_StartReturn_8014061C(entity);
        return;
    }

    dst = &entity->dir.vx;
    dst[0] = entity->velX;
    dst[1] = entity->velY;
    dst[2] = entity->velZ;
    entity->flags.w = (entity->flags.w & 0xFF3FFFFF) | 0x800000;
    Obj_ApplyVelocity_80055510(entity);
    entity->hit[0] = Zako_AddHitSphereNear_80058240(entity, (s16)(entity->radius + 0x32), entity->posX,
                                  (s16)(entity->posY - 0x1E), (s16)entity->posZ, 1, 0x103);
}
