#include "ctx.h"
#include "zako.h"

extern void Effect_SpawnSmoke_8006D5A8(s16 *);
extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s32, s32, s32);

void ZakoAI_Type14_AddBodyHitSphere_8013EBBC(Zako *arg0, s16 arg1, s16 arg2, s16 arg3) {
    s16 sp[3];

    sp[0] = arg1;
    sp[1] = arg2;
    sp[2] = arg3;
    Effect_SpawnSmoke_8006D5A8(sp);
    Zako_AddHitSphereNear_80058240(arg0, (s16)(arg0->radius + 0x32), sp[0], sp[1], (s32)sp[2], (s32)arg0->attack, (s32)arg0->collFlags);
}
