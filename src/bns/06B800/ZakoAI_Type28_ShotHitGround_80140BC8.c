#include "ctx.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern s16 Ground_GetHeight_80043420(s16 x, s16 y, s16 z);

s32 ZakoAI_Type28_ShotHitGround_80140BC8(Vec3s16 *arg0) {
    return Ground_GetHeight_80043420(arg0->x, arg0->y, arg0->z) < arg0->y;
}
