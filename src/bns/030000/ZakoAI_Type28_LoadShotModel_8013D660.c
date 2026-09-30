#include "ctx.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern void Zako_LoadModel_80052058(u8 *a, s32 b);
extern void Zako_LoadAnims_800520C8(u8 *a, s32 b);

void ZakoAI_Type28_LoadShotModel_8013D660(s32 arg0, u8 *arg1, s32 arg2) {
    Zako_LoadModel_80052058(arg1, arg2);
    Zako_LoadAnims_800520C8(arg1, arg2);
    *(s16 *)(arg1 + 0x5C) = 0;
    *(s16 *)(arg1 + 0x66) = 3;
    *(Unk8 *)(arg1 + 0x60) = *(Unk8 *)(arg0 + 0x60);
    *(s32 *)(arg1 + 0x24) = *(s32 *)(arg0 + 0x24);
    *(s32 *)(arg1 + 0x28) = *(s32 *)(arg0 + 0x28);
    *(s32 *)(arg1 + 0x2C) = *(s32 *)(arg0 + 0x2C);
}
