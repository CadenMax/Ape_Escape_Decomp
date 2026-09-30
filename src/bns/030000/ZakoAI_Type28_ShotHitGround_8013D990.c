#include "ctx.h"

extern s32 Ground_GetHeight_80043420(s32 x, s32 y, s32 z);

s32 ZakoAI_Type28_ShotHitGround_8013D990(SVECTOR *shot) {
    return Ground_GetHeight_80043420(shot->vx, shot->vy, shot->vz) < shot->vy;
}
