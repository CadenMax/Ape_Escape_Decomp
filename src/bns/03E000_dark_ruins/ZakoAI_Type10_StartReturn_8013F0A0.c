#include "ctx.h"
#include "zako.h"

extern s32 Math_AngleXZ_80046360(s32, s32);

void ZakoAI_Type10_StartReturn_8013F0A0(Zako *self) {
    s32 angle;

    self->state = 4;
    self->anim = 0;
    self->animFrame = *self->animTable;
    self->flags.w &= 0xFF3FFFFF;
    angle = Math_AngleXZ_80046360(self->homeX - self->posX, self->homeZ - self->posZ) + 0x1000;
    self->orbitAngle = angle % 0x1000;
}
