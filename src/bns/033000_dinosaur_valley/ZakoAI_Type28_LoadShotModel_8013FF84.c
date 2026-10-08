#include "ctx.h"

typedef struct {
    u8 b[8];
} Blk8;

extern void Zako_SetTypeModel_80052058(u8 *a, s32 b);
extern void Zako_GetAnimTable_800520C8(u8 *a, s32 b);

void ZakoAI_Type28_LoadShotModel_8013FF84(s32 src, u8 *model, s32 id) {
    Zako_SetTypeModel_80052058(model, id);
    Zako_GetAnimTable_800520C8(model, id);
    *(s16 *)(model + 0x5C) = 0;
    *(s16 *)(model + 0x66) = 3;
    *(Blk8 *)(model + 0x60) = *(Blk8 *)(src + 0x60);
    *(s32 *)(model + 0x24) = *(s32 *)(src + 0x24);
    *(s32 *)(model + 0x28) = *(s32 *)(src + 0x28);
    *(s32 *)(model + 0x2C) = *(s32 *)(src + 0x2C);
}
