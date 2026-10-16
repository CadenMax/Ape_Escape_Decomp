#include "ctx.h"
#include "zako.h"

extern void Effect_DrawGlow_8006AC50(SVECTOR *, int, int);

void ZakoAI_Type10_DrawGlow_8013DC3C(Zako *z) {
    SVECTOR pos;
    SVECTOR *src;

    src = (SVECTOR *)z->attach0;
    pos.vx = src->vx;
    pos.vy = src->vy + 0xDC;
    pos.vz = src->vz;
    Effect_DrawGlow_8006AC50(&pos, 2, 1);
}
