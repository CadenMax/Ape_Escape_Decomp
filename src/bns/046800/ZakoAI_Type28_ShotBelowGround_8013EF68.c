#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s32 Ground_GetHeight_80043420(s32 x, s32 y, s32 z);

s32 ZakoAI_Type28_ShotBelowGround_8013EF68(Vec3s *arg0) {
    return Ground_GetHeight_80043420(arg0->x, arg0->y, arg0->z) < arg0->y;
}
