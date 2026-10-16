#include "ctx.h"
#include "zako.h"

s32 Zako_IsOutsideArea_80055390(Zako *z, s16 margin) {
    s32 dx;
    s32 dz;
    s32 r;

    dx = z->homeX - (z->posX + z->velX);
    dz = z->homeZ - (z->posZ + z->velZ);
    r = z->areaRadius + margin;
    return (r * r) < (dx * dx) + (dz * dz);
}
