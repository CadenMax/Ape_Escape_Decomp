#include "ctx.h"

typedef struct Unk801402B4 {
    s16 x;                              // ZakoType28Shot.x
    s16 y;                              // ZakoType28Shot.y
    s16 z;                              // ZakoType28Shot.z
} Unk801402B4;

extern s16 Ground_GetHeight_80043420(s16, s16, s16);

s32 ZakoAI_Type28_ShotHitGround_801402B4(Unk801402B4 *shot) {
    return Ground_GetHeight_80043420(shot->x, shot->y, shot->z) < shot->y;
}
