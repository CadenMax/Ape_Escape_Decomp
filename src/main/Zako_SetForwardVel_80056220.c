#include "ctx.h"
#include "zako.h"

void Zako_SetForwardVel_80056220(Zako *arg0, s16 arg1) {
    arg0->velX = (arg0->dir.vx * arg1) >> 12;
    arg0->velZ = (arg0->dir.vz * arg1) >> 12;
}
