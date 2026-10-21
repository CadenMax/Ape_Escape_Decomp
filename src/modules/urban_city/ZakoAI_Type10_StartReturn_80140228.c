#include "ctx.h"
#include "zako.h"

extern s32 Math_AngleXZ_80046360(s32, s32);

void ZakoAI_Type10_StartReturn_80140228(Zako *z) {
    s32 angle;
    s32 wrapped;
    s32 rounded;

    z->state = 4;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->flags.w = z->flags.w & 0xFF3FFFFF;
    angle = Math_AngleXZ_80046360(z->homeX - z->posX, z->homeZ - z->posZ);
    wrapped = angle + 0x1000;
    rounded = wrapped;

    if (wrapped < 0) {
        rounded = angle + 0x1FFF;
    }

    z->orbitAngle = (s16) (wrapped - ((rounded >> 12) << 12));
}
