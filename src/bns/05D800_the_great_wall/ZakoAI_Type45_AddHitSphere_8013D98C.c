#include "ctx.h"
#include "zako.h"

extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type45_AddHitSphere_8013D98C(Zako *z) {
    Zako_AddHitSphereNear_80058240(z, 0x12C, (s16)z->posX, (s16)(z->posY - 0x12C), (s16)z->posZ, 0xA01, 0x200);
}
