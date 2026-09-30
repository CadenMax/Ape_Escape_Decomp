#include "ctx.h"
#include "zako.h"

extern s32 Math_AngleXZ_80046360(s32 x, s32 y);

void ZakoAI_Type10_StartReturn_8013DC88(Zako *arg0) {
    s32 temp;

    arg0->state = 4;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    arg0->flags.w = arg0->flags.w & 0xFF3FFFFF;
    temp = Math_AngleXZ_80046360(arg0->homeX - arg0->posX, arg0->homeZ - arg0->posZ) + 0x1000;
    arg0->orbitAngle = temp % 0x1000;
}
