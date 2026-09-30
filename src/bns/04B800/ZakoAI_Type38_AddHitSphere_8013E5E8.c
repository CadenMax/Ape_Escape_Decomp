#include "ctx.h"
#include "zako.h"

extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type38_AddHitSphere_8013E5E8(Zako *z) {
    z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xAA, (s16)z->posX, (s16)(z->rootTrans[1] - 0x78), (s16)z->posZ, 1, 0x202);
}
