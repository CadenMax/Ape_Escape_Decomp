#include "ctx.h"
#include "zako.h"

extern void memset(void *, int, int);
extern void Effect_StartLightColumn_8006B37C(SVECTOR *);

void ZakoAI_Type19_StartColumnEffect_8013EB20(Zako *z) {
    SVECTOR fxPos;
    SVECTOR pos;

    memset(&pos, 0, 8);
    pos.vx = z->posX;
    pos.vy = z->posY;
    pos.vz = z->posZ;
    fxPos = pos;
    Effect_StartLightColumn_8006B37C(&fxPos);
}
