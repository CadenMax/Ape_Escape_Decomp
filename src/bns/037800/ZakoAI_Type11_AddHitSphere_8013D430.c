#include "ctx.h"
#include "zako.h"

extern s32 Zako_AddHitSphereNear_80058240(Zako *arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);

void ZakoAI_Type11_AddHitSphere_8013D430(Zako *arg0, s32 arg1, s16 arg2, s16 arg3) {
    arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0xC8,
                                 (u16)arg0->posX - ((arg0->dir.vx * arg1) >> 12),
                                 (s16)arg0->posY,
                                 (u16)arg0->posZ - ((arg0->dir.vz * arg1) >> 12),
                                 arg2, arg3);
}
