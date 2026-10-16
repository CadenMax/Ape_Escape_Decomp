#include "ctx.h"

extern s16 Ground_GetHeight_80043420(s16 a, s16 b, s16 c);

s32 ZakoAI_Type42_ShotHitGround_8013D948(s16 *pos) {
    return Ground_GetHeight_80043420(pos[0], pos[1], pos[2]) < pos[1];
}
