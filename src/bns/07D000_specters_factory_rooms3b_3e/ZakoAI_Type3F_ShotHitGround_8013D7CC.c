#include "ctx.h"

typedef struct Unk8013D7CC {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk8013D7CC;

extern s16 Ground_GetHeight_80043420(s16 arg0, s16 arg1, s16 arg2);

s32 ZakoAI_Type3F_ShotHitGround_8013D7CC(Unk8013D7CC *pos) {
    return Ground_GetHeight_80043420(pos->unk0, pos->unk2, pos->unk4) < pos->unk2;
}
