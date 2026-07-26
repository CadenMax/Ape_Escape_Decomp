#include "ctx.h"

typedef struct {
    u8 pad00[0x24];
    s32 unk24;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x48 - 0x2E];
    s16 unk48;
    s16 unk4A;
    s32 unk4C;
    s32 unk50;
} Struct800F51E0;

extern Struct800F51E0 D_800F51E0;

void func_8007AAC4(void) {
    D_800F51E0.unk48 = -1;
    D_800F51E0.unk24 = 0;
    D_800F51E0.unk28 = 0;
    D_800F51E0.unk2A = 0;
    D_800F51E0.unk2C = 0;
    D_800F51E0.unk4A = 0x1000;
    D_800F51E0.unk4C = 0;
    D_800F51E0.unk50 = 0;
}
