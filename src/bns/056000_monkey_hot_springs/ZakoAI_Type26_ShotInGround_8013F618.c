#include "ctx.h"

extern s32 Ground_GetHeight_80043420(s32, s32, s32);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk8013F618;

s32 ZakoAI_Type26_ShotInGround_8013F618(Unk8013F618 *shot) {
    return Ground_GetHeight_80043420(shot->unk0, shot->unk2, shot->unk4) < shot->unk2;
}
