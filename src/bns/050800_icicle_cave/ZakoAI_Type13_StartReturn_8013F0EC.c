#include "ctx.h"
#include "zako.h"

extern s32 Math_AngleXZ_80046360(s32, s32);

void ZakoAI_Type13_StartReturn_8013F0EC(Zako *z) {
    s32 angle;
    s32 opposite;
    s32 var_v0;

    z->state = 4;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->flags.w = z->flags.w & 0xFF3FFFFF;
    angle = Math_AngleXZ_80046360(z->homeX - z->posX, z->homeZ - z->posZ);
    opposite = angle + 0x1000;
    var_v0 = opposite;
    if (opposite < 0) {
        var_v0 = angle + 0x1FFF;
    }
    z->orbitAngle = opposite - ((var_v0 >> 12) << 12);
}
