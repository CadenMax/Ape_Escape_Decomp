#include "ctx.h"
#include "zako.h"

s32 Zako_IsOutsideArea_80055390(Zako *arg0, s16 arg1) {
    s32 dx;
    s32 dz;
    s32 r;

    dx = arg0->homeX - (arg0->posX + arg0->velX);
    dz = arg0->homeZ - (arg0->posZ + arg0->velZ);
    r = arg0->areaRadius + arg1;
    return (r * r) < (dx * dx) + (dz * dz);
}
