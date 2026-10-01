#include "ctx.h"
#include "zako.h"

void Zako_SetForwardVel_80056220(Zako *z, s16 speed) {
    z->velX = (z->dir.vx * speed) >> 12;
    z->velZ = (z->dir.vz * speed) >> 12;
}
