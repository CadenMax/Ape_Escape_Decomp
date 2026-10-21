#include "ctx.h"
#include "zako.h"

extern s32 Math_AngleXZ_80046360(s32 x, s32 y);

void ZakoAI_Type13_StartReturn_8013EF6C(Zako *z) {
    s32 angle;
    s32 temp_v1;
    s32 var_v0;

    z->state = 4;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->flags.w = z->flags.w & 0xFF3FFFFF;
    angle = Math_AngleXZ_80046360(z->homeX - z->posX, z->homeZ - z->posZ);
    temp_v1 = angle + 0x1000;
    var_v0 = temp_v1;

    if (temp_v1 < 0) {
        var_v0 = angle + 0x1FFF;
    }

    z->orbitAngle = temp_v1 - ((var_v0 >> 12) << 12);
}
