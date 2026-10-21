#include "ctx.h"
#include "zako.h"

extern s32 Math_AngleXZ_80046360(s32, s32);

void ZakoAI_Type10_StartReturn_8014061C(Zako *z) {
    s32 angle;
    s32 sum;
    s32 rounded;

    z->state = 4;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->flags.w = z->flags.w & 0xFF3FFFFF;
    angle = Math_AngleXZ_80046360(z->homeX - z->posX, z->homeZ - z->posZ);
    sum = angle + 0x1000;
    rounded = sum;

    if (sum < 0) {
        rounded = angle + 0x1FFF;
    }

    z->orbitAngle = (s16) (sum - ((rounded >> 0xC) << 0xC));
}
