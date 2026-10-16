#include "ctx.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern void Zako_SetTypeModel_80052058(u8 *a, s32 b);
extern void Zako_GetAnimTable_800520C8(u8 *a, s32 b);

void ZakoAI_Type28_LoadShotModel_8013D660(s32 src, u8 *model, s32 modelId) {
    Zako_SetTypeModel_80052058(model, modelId);
    Zako_GetAnimTable_800520C8(model, modelId);
    *(s16 *)(model + 0x5C) = 0;
    *(s16 *)(model + 0x66) = 3;
    *(Unk8 *)(model + 0x60) = *(Unk8 *)(src + 0x60);
    *(s32 *)(model + 0x24) = *(s32 *)(src + 0x24);
    *(s32 *)(model + 0x28) = *(s32 *)(src + 0x28);
    *(s32 *)(model + 0x2C) = *(s32 *)(src + 0x2C);
}
