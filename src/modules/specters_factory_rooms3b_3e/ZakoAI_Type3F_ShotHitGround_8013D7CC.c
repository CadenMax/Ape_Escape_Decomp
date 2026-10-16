#include "ctx.h"

typedef struct Unk8013D7CC {
    s16 x;                              // shot position x
    s16 y;                              // shot position y
    s16 z;                              // shot position z
} Unk8013D7CC;

extern s16 Ground_GetHeight_80043420(s16 arg0, s16 arg1, s16 arg2);

s32 ZakoAI_Type3F_ShotHitGround_8013D7CC(Unk8013D7CC *pos) {
    return Ground_GetHeight_80043420(pos->x, pos->y, pos->z) < pos->y;
}
