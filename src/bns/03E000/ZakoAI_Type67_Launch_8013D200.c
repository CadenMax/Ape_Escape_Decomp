#include "ctx.h"
#include "zako.h"

void ZakoAI_Type67_Launch_8013D200(Zako *actor, s16 arg1, s16 arg2) {
    actor->velY = -0x2D;
    actor->velX = arg1;
    actor->velZ = arg2;
    actor->flags.w = (actor->flags.w & ~0x20) | 0x400;
}
