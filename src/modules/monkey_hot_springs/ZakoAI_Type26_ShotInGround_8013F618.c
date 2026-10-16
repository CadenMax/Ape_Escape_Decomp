#include "ctx.h"

extern s32 Ground_GetHeight_80043420(s32, s32, s32);

typedef struct {
    s16 x;                              // ZakoType26Shot.x
    s16 y;                              // ZakoType26Shot.y
    s16 z;                              // ZakoType26Shot.z
} Unk8013F618;

s32 ZakoAI_Type26_ShotInGround_8013F618(Unk8013F618 *shot) {
    return Ground_GetHeight_80043420(shot->x, shot->y, shot->z) < shot->y;
}
