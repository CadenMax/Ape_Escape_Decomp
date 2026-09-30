#include "ctx.h"
#include "zako.h"

extern void Effect_SpawnSmoke_8006D5A8(SVECTOR *);
extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s32, s32, s32);

void ZakoAI_Type14_AddHitSphere_8013ED30(Zako *arg0, s16 arg1, s16 arg2, s16 arg3) {
    SVECTOR sp20;

    sp20.vx = arg1;
    sp20.vy = arg2;
    sp20.vz = arg3;
    Effect_SpawnSmoke_8006D5A8(&sp20);
    Zako_AddHitSphereNear_80058240(arg0, (s16)(arg0->radius + 0x32), sp20.vx, sp20.vy, (s32)sp20.vz, (s32)arg0->attack, (s32)arg0->collFlags);
}
