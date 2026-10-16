#include "ctx.h"
#include "zako.h"

extern s32 Math_AngleXZ_80046360(s32, s32);

void ZakoAI_Type13_StartReturn_8013FFD4(Zako *z) {
    z->state = 4;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->flags.w &= 0xFF3FFFFF;
    z->orbitAngle = (Math_AngleXZ_80046360(z->homeX - z->posX, z->homeZ - z->posZ) + 0x1000) % 0x1000;
}
