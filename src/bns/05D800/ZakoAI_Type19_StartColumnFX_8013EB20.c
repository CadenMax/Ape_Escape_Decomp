#include "ctx.h"
#include "zako.h"

extern void func_800A3820(void *, int, int);
extern void Effect_BigBurst_8006B37C(SVECTOR *);

void ZakoAI_Type19_StartColumnFX_8013EB20(Zako *arg0) {
    SVECTOR sp10;
    SVECTOR sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.vx = arg0->posX;
    sp18.vy = arg0->posY;
    sp18.vz = arg0->posZ;
    sp10 = sp18;
    Effect_BigBurst_8006B37C(&sp10);
}
