#include "ctx.h"
#include "zako.h"

s32 ZakoAI_Type38_AtHome_8013D240(Zako *z) {
    s32 dx;
    s32 dz;

    dx = z->homeX - z->posX;
    dz = z->homeZ - z->posZ;
    return ((dx * dx) + (dz * dz)) < 0x121;
}
