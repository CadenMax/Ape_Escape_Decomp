#include "ctx.h"
#include "zako.h"

extern s32 Math_AngleXZ_80046360(s32 x, s32 y);

void ZakoAI_Type10_StartReturn_8013DDAC(Zako *z, Zako *unused) {
    s32 temp;

    z->state = 4;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->flags.w = z->flags.w & 0xFF3FFFFF;
    temp = Math_AngleXZ_80046360(z->homeX - z->posX, z->homeZ - z->posZ);
    z->orbitAngle = (temp + 0x1000) % 0x1000;
}
