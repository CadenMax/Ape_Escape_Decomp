#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s16 Ground_GetHeight_80043420(s16, s16, s16);

s32 ZakoAI_Type42_ShotHitGround_8013FA7C(Vec3s *arg0) {
    return Ground_GetHeight_80043420(arg0->x, arg0->y, arg0->z) < arg0->y;
}
