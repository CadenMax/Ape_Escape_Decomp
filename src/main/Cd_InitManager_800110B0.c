#include "ctx.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u8 pad18[4];
    u32 unk1C;
    u32 unk20;
    u32 unk24;
    u8 pad28[4];
    u32 unk2C;
    u8 pad30[4];
    u32 unk34;
    u8 pad38[0x70 - 0x38];
    u8 unk70;
    u8 pad71[3];
    s16 unk74;
    s16 unk76;
} StructE3950;

extern StructE3950 D_800E3950;

s32 Cd_InitManager_800110B0(void) {
    D_800E3950.unk0 = 0x50000;
    D_800E3950.unk4 = -1;
    D_800E3950.unk10 = -1;
    D_800E3950.unk14 = -1;
    D_800E3950.unk24 = -1;
    D_800E3950.unk8 = 0;
    D_800E3950.unkC = 0;
    D_800E3950.unk1C = 0;
    D_800E3950.unk20 = 0;
    D_800E3950.unk74 = 0;
    D_800E3950.unk76 = 0;
    D_800E3950.unk2C = 0;
    D_800E3950.unk34 = 0;
    D_800E3950.unk70 = 0x80;
    return 0;
}
