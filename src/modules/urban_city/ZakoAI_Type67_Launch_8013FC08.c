#include "ctx.h"
#include "zako.h"

void ZakoAI_Type67_Launch_8013FC08(Zako *z, s16 vx, s16 vz) {
    z->velY = -0x2D;
    z->velX = vx;
    z->velZ = vz;
    z->flags.w = (z->flags.w & ~0x20) | 0x400;
}
