#include "ctx.h"
#include "zako.h"

extern Zako *D_80140D4C_type39;

s32 ZakoAI_Type22_NearType39_8013FE5C(Zako *arg0, s32 arg1) {
    s32 dx;
    s32 dz;
    s32 r;

    dx = arg0->posX - D_80140D4C_type39->posX;
    dz = arg0->posZ - D_80140D4C_type39->posZ;
    r = arg1 + 0x800;
    return ((dx * dx) + (dz * dz)) < (r * r);
}
