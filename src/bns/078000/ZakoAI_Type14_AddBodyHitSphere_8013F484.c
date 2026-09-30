#include "ctx.h"
#include "zako.h"

extern void Effect_SpawnSmoke_8006D5A8(SVECTOR *v);
extern void Zako_AddHitSphereNear_80058240(Zako *o, s16 a, s16 b, s16 c, s32 d, s32 e, s32 f);

void ZakoAI_Type14_AddBodyHitSphere_8013F484(Zako *arg0, s16 arg1, s16 arg2, s16 arg3) {
    SVECTOR sp20;

    sp20.vx = arg1;
    sp20.vy = arg2;
    sp20.vz = arg3;
    Effect_SpawnSmoke_8006D5A8(&sp20);
    Zako_AddHitSphereNear_80058240(arg0, (s16)(arg0->radius + 0x32), sp20.vx, sp20.vy, (s32)sp20.vz, (s32)arg0->attack, (s32)arg0->collFlags);
}
