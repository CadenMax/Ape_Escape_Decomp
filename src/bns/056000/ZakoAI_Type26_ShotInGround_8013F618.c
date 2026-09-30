#include "ctx.h"

extern s32 Ground_GetHeight_80043420(s32, s32, s32);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk8013F618;

s32 ZakoAI_Type26_ShotInGround_8013F618(Unk8013F618 *arg0) {
    return Ground_GetHeight_80043420(arg0->unk0, arg0->unk2, arg0->unk4) < arg0->unk2;
}
