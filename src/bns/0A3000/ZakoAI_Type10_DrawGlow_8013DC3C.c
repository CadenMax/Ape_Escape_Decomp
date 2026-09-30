#include "ctx.h"
#include "zako.h"

extern void Effect_DrawGlow_8006AC50(SVECTOR *, int, int);

void ZakoAI_Type10_DrawGlow_8013DC3C(Zako *arg0) {
    SVECTOR sp10;
    SVECTOR *p;

    p = (SVECTOR *)arg0->attach0;
    sp10.vx = p->vx;
    sp10.vy = p->vy + 0xDC;
    sp10.vz = p->vz;
    Effect_DrawGlow_8006AC50(&sp10, 2, 1);
}
