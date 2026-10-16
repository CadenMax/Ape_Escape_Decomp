#include "ctx.h"
#include "zako.h"

extern s32 Zako_AddHitSphereNear_80058240(Zako *arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);

void ZakoAI_Type11_AddHitSphere_8013D430(Zako *z, s32 back, s16 attack, s16 collFlags) {
    z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xC8,
                                 (u16)z->posX - ((z->dir.vx * back) >> 12),
                                 (s16)z->posY,
                                 (u16)z->posZ - ((z->dir.vz * back) >> 12),
                                 attack, collFlags);
}
