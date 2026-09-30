#include "ctx.h"

extern s16 Ground_GetHeight_80043420(s16 a, s16 b, s16 c);

s32 ZakoAI_Type42_ShotHitGround_8013D948(s16 *arg0) {
    return Ground_GetHeight_80043420(arg0[0], arg0[1], arg0[2]) < arg0[1];
}
