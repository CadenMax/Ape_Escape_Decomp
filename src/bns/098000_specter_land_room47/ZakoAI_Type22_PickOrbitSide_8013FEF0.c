#include "ctx.h"
#include "zako.h"

extern Zako *D_80140D4C_type39;

void ZakoAI_Type22_PickOrbitSide_8013FEF0(Zako *self) {
    s32 h1;
    s32 x;
    s32 z;
    s32 dz;
    Zako *o;

    h1 = self->homeX;
    x = self->posX;
    o = D_80140D4C_type39;
    z = self->posZ;
    dz = self->homeZ - z;
    self->flags.w = (self->flags.w & 0xFFF7FFFF) |
        ((u32) (((h1 - x) * (o->posZ - z)) - ((o->posX - x) * dz)) >> 0x1F) << 0x13;
}
