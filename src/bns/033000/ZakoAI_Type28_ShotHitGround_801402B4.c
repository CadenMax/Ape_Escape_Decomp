#include "ctx.h"

typedef struct Unk801402B4 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk801402B4;

extern s16 Ground_GetHeight_80043420(s16, s16, s16);

s32 ZakoAI_Type28_ShotHitGround_801402B4(Unk801402B4 *arg0) {
    return Ground_GetHeight_80043420(arg0->unk0, arg0->unk2, arg0->unk4) < arg0->unk2;
}
