#include "ctx.h"
#include "zako.h"

extern s32 Zako_AddGrabHitSphere_80058344(Zako *, SVECTOR *, s16);

void ZakoAI_Type04_AddHitSphereRaised_8013D208(Zako *arg0, s16 arg1) {
    SVECTOR sp10;
    SVECTOR *temp_v1;

    temp_v1 = (SVECTOR *)arg0->attach1;
    sp10.vx = temp_v1->vx;
    sp10.vy = temp_v1->vy + 0x64;
    sp10.vz = temp_v1->vz;
    arg0->hit[0] = Zako_AddGrabHitSphere_80058344(arg0, &sp10, arg1);
}
