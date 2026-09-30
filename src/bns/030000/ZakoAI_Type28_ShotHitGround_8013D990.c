#include "ctx.h"

extern s32 Ground_GetHeight_80043420(s32 x, s32 y, s32 z);

s32 ZakoAI_Type28_ShotHitGround_8013D990(SVECTOR *arg0) {
    return Ground_GetHeight_80043420(arg0->vx, arg0->vy, arg0->vz) < arg0->vy;
}
