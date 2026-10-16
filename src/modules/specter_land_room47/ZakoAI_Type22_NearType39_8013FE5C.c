#include "ctx.h"
#include "zako.h"

extern Zako *D_80140D4C_type39;

s32 ZakoAI_Type22_NearType39_8013FE5C(Zako *z, s32 radius) {
    s32 dx;
    s32 dz;
    s32 r;

    dx = z->posX - D_80140D4C_type39->posX;
    dz = z->posZ - D_80140D4C_type39->posZ;
    r = radius + 0x800;
    return ((dx * dx) + (dz * dz)) < (r * r);
}
