#include "ctx.h"
#include "zako.h"

extern s32 Zako_AddHitSphereNear_80058240(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void ZakoAI_Type38_AddHitSphere_8013D0EC(Zako *z) {
    z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xAA, (s16)z->posX, (s16) (z->rootTrans[1] - 0x78), (s16)z->posZ, 1, 0x202);
}
