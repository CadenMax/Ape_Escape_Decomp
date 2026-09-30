#include "ctx.h"
#include "zako.h"

extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void func_8013D98C(Zako *arg0) {
    Zako_AddHitSphereNear_80058240(arg0, 0x12C, (s16)arg0->posX, (s16)(arg0->posY - 0x12C), (s16)arg0->posZ, 0xA01, 0x200);
}
