#include "ctx.h"
#include "zako.h"

void ZakoAI_Type67_Launch_8013FC08(Zako *arg0, s16 arg1, s16 arg2) {
    arg0->velY = -0x2D;
    arg0->velX = arg1;
    arg0->velZ = arg2;
    arg0->flags.w = (arg0->flags.w & ~0x20) | 0x400;
}
