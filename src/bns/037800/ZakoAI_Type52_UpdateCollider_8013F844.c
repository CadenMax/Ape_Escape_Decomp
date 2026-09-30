#include "ctx.h"
#include "zako.h"

extern VECTOR D_80143170_type52Collider;

void ZakoAI_Type52_UpdateCollider_8013F844(Zako *arg0) {
    s32 x;
    s32 z;

    x = arg0->dir.vx;
    z = arg0->dir.vz;
    D_80143170_type52Collider.vx = arg0->posX + ((x * 75) >> 9);
    D_80143170_type52Collider.vy = arg0->posY + 0x212;
    D_80143170_type52Collider.vz = arg0->posZ + ((z * 75) >> 9);
}
