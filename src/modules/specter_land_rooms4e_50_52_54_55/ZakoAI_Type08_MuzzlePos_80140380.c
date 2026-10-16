#include "ctx.h"
#include "zako.h"

void ZakoAI_Type08_MuzzlePos_80140380(Zako *z, SVECTOR *out, s32 dist) {
    out->vx = z->posX + ((z->dir.vx * dist) >> 12);
    out->vy = (z->posY + ((z->dir.vy * dist) >> 12)) - 0x4C;
    out->vz = z->posZ + ((z->dir.vz * dist) >> 12);
}
