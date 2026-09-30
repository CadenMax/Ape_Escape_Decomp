#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[0x10];
    u8 unk20;
    u8 unk21;
    u8 unk22;
} D_800DF898_t;

extern D_800DF898_t D_800DF898;

void DebugText_Reset_8008C470(void) {
    D_800DF898.unk0 = 0;
    D_800DF898.unk4 = 0x10;
    D_800DF898.unk8 = 0;
    D_800DF898.unkC = 0;
    D_800DF898.unk20 = 0x80;
    D_800DF898.unk21 = 0x80;
    D_800DF898.unk22 = 0x80;
}
