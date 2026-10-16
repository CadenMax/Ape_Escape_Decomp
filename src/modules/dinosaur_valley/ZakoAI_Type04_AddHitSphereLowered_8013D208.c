#include "ctx.h"
#include "zako.h"

extern s32 Zako_AddGrabHitSphere_80058344(Zako *, SVECTOR *, s16);

void ZakoAI_Type04_AddHitSphereLowered_8013D208(Zako *z, s16 radius) {
    SVECTOR pos;
    SVECTOR *att;

    att = (SVECTOR *)z->attach1;
    pos.vx = att->vx;
    pos.vy = att->vy + 0x64;
    pos.vz = att->vz;
    z->hit[0] = Zako_AddGrabHitSphere_80058344(z, &pos, radius);
}
