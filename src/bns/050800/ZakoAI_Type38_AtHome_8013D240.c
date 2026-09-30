#include "ctx.h"
#include "zako.h"

s32 ZakoAI_Type38_AtHome_8013D240(Zako *arg0) {
    s32 dx;
    s32 dz;

    dx = arg0->homeX - arg0->posX;
    dz = arg0->homeZ - arg0->posZ;
    return ((dx * dx) + (dz * dz)) < 0x121;
}
