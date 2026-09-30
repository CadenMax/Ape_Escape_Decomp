#include "ctx.h"
#include "zako.h"

extern s32 Math_AngleXZ_80046360(s32, s32);

void ZakoAI_Type10_StartReturn_8014061C(Zako *arg0) {
    s32 temp_v0;
    s32 temp_v1;
    s32 var_v0;

    arg0->state = 4;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    arg0->flags.w = arg0->flags.w & 0xFF3FFFFF;
    temp_v0 = Math_AngleXZ_80046360(arg0->homeX - arg0->posX, arg0->homeZ - arg0->posZ);
    temp_v1 = temp_v0 + 0x1000;
    var_v0 = temp_v1;
    if (temp_v1 < 0) {
        var_v0 = temp_v0 + 0x1FFF;
    }
    arg0->orbitAngle = (s16) (temp_v1 - ((var_v0 >> 0xC) << 0xC));
}
