#include "ctx.h"
#include "zako.h"

extern VECTOR D_80143170_type52Collider;

void ZakoAI_Type52_UpdateCollider_8013F844(Zako *self) {
    s32 x;
    s32 z;

    x = self->dir.vx;
    z = self->dir.vz;
    D_80143170_type52Collider.vx = self->posX + ((x * 75) >> 9);
    D_80143170_type52Collider.vy = self->posY + 0x212;
    D_80143170_type52Collider.vz = self->posZ + ((z * 75) >> 9);
}
