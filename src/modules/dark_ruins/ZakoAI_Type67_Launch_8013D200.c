#include "ctx.h"
#include "zako.h"

void ZakoAI_Type67_Launch_8013D200(Zako *z, s16 velX, s16 velZ) {
    z->velY = -0x2D;
    z->velX = velX;
    z->velZ = velZ;
    z->flags.w = (z->flags.w & ~0x20) | 0x400;
}
