#include "ctx.h"
#include "zako.h"

extern s32 Math_AngleXZ_80046360(s32 x, s32 y);

void ZakoAI_Type10_StartReturn_8013DDAC(Zako *a, Zako *b) {
    s32 temp;

    a->state = 4;
    a->anim = 0;
    a->animFrame = *a->animTable;
    a->flags.w = a->flags.w & 0xFF3FFFFF;
    temp = Math_AngleXZ_80046360(a->homeX - a->posX, a->homeZ - a->posZ);
    a->orbitAngle = (temp + 0x1000) % 0x1000;
}
