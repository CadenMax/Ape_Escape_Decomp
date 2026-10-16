#include "ctx.h"

typedef struct Blob8 {
    u8 b[8];
} Blob8;

extern void Zako_SetTypeModel_80052058(u8 *a, s32 b);
extern void Zako_GetAnimTable_800520C8(u8 *a, s32 b);

void ZakoAI_Type28_LoadShotModel_80140898(s32 src, u8 *dst, s32 id) {
    Zako_SetTypeModel_80052058(dst, id);
    Zako_GetAnimTable_800520C8(dst, id);
    *(s16 *)(dst + 0x5C) = 0;
    *(s16 *)(dst + 0x66) = 3;
    *(Blob8 *)(dst + 0x60) = *(Blob8 *)(src + 0x60);
    *(s32 *)(dst + 0x24) = *(s32 *)(src + 0x24);
    *(s32 *)(dst + 0x28) = *(s32 *)(src + 0x28);
    *(s32 *)(dst + 0x2C) = *(s32 *)(src + 0x2C);
}
