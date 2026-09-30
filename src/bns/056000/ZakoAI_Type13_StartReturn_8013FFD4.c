#include "ctx.h"
#include "zako.h"

extern s32 Math_AngleXZ_80046360(s32, s32);

void ZakoAI_Type13_StartReturn_8013FFD4(Zako *arg0) {
    arg0->state = 4;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    arg0->flags.w &= 0xFF3FFFFF;
    arg0->orbitAngle = (Math_AngleXZ_80046360(arg0->homeX - arg0->posX, arg0->homeZ - arg0->posZ) + 0x1000) % 0x1000;
}
