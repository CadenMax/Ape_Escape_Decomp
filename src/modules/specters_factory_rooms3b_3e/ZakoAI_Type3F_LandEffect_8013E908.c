#include "ctx.h"
#include "zako.h"

extern u8 D_80141B10_landRings[];
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, int, int, int);

void ZakoAI_Type3F_LandEffect_8013E908(Zako *z) {
    SVECTOR pos;

    pos.vx = z->posX;
    pos.vy = z->posY - 0x40;
    pos.vz = z->posZ;
    Effect_SpawnRings_800702E4(&pos, D_80141B10_landRings, 1, 0, 0);
    Effect_SpawnRings_800702E4(&pos, D_80141B10_landRings + 0x54, 1, 0, 0);
}
