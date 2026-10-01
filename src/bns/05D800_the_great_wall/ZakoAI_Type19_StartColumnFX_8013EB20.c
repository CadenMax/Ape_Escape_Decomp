#include "ctx.h"
#include "zako.h"

extern void func_800A3820(void *, int, int);
extern void Effect_BigBurst_8006B37C(SVECTOR *);

void ZakoAI_Type19_StartColumnFX_8013EB20(Zako *z) {
    SVECTOR fxPos;
    SVECTOR pos;

    func_800A3820(&pos, 0, 8);
    pos.vx = z->posX;
    pos.vy = z->posY;
    pos.vz = z->posZ;
    fxPos = pos;
    Effect_BigBurst_8006B37C(&fxPos);
}
