#include "ctx.h"
#include "zako.h"

extern u8 D_80141B10_landRings[];
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, int, int, int);

void ZakoAI_Type3F_LandFX_8013E908(Zako *arg0) {
    SVECTOR sp18;

    sp18.vx = arg0->posX;
    sp18.vy = arg0->posY - 0x40;
    sp18.vz = arg0->posZ;
    Effect_SpawnRings_800702E4(&sp18, D_80141B10_landRings, 1, 0, 0);
    Effect_SpawnRings_800702E4(&sp18, D_80141B10_landRings + 0x54, 1, 0, 0);
}
