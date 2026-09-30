#include "ctx.h"
#include "zako.h"

extern Zako *D_80140D4C_type39;

void ZakoAI_Type22_PickOrbitSide_8013FEF0(Zako *arg0) {
    s32 h1;
    s32 x;
    s32 z;
    s32 dz;
    Zako *o;

    h1 = arg0->homeX;
    x = arg0->posX;
    o = D_80140D4C_type39;
    z = arg0->posZ;
    dz = arg0->homeZ - z;
    arg0->flags.w = (arg0->flags.w & 0xFFF7FFFF) |
        ((u32) (((h1 - x) * (o->posZ - z)) - ((o->posX - x) * dz)) >> 0x1F) << 0x13;
}
