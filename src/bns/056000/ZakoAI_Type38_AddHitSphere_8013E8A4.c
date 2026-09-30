#include "ctx.h"
#include "zako.h"

extern s32 Zako_AddHitSphereNear_80058240(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void ZakoAI_Type38_AddHitSphere_8013E8A4(Zako *arg0) {
    arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0xAA, (s16)arg0->posX, (s16) (arg0->rootTrans[1] - 0x78), (s16)arg0->posZ, 1, 0x202);
}
