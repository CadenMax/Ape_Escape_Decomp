#include "ctx.h"

typedef struct {
    s16 unk0;
    u8 pad2[0x16];
    u8 unk18[0x10];
    u8 unk28[0x20];
    u8 unk48[0x20];
    u16 unk68[0x80];
    s32 unk168[0x63];
    u8 unk2F4[0x2F0];
    u8 pad5E4[0x690 - 0x5E4];
    s32 unk690[0x20];
    s32 unk710;
    s32 unk714;
    u8 pad718[0x794 - 0x718];
    s32 unk794;
} UnkE00D8;

extern UnkE00D8 D_800E00D8;
extern u8 D_800DF8E0[][8];
extern u8 D_800DFD30_levelStatus[];
extern u8 D_800DFD58[];
extern s32 D_800DFE00[];
extern s32 D_800DFD80[];

typedef struct { s32 a; s32 b; s32 c; s32 arr[8]; s32 d; s32 e; } S8C;
extern s32 D_800DFE8C;
extern s32 D_800DFE90;
extern s32 D_800DFE98[];
extern s32 D_800DFEB8;
extern s32 D_800DFEBC;




extern void Save_ClearCoins_80084990(void);
extern s32 Save_PackHeader_80095E24(void);

s32 Save_NewGame_80095A40(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 0x6A; i++) {
        for (j = 0; j < 8; j++) {
            D_800DF8E0[i][j] = 0;
        }
    }
    for (i = 0; i < 0x23; i++) {
        D_800DFD30_levelStatus[i] = 0;
        D_800DFD58[i] = 0;
        D_800DFE00[i] = -1;
    }
    Save_ClearCoins_80084990();
    D_800E00D8.unk0 = 1;
    Save_PackHeader_80095E24();
    for (i = 0; i < 0x10; i++) {
        D_800E00D8.unk18[i] = 0;
    }
    for (i = 0; i < 0x2F0; i++) {
        D_800E00D8.unk2F4[i] = 0;
    }
    for (i = 0; i < 0x20; i++) {
        D_800E00D8.unk28[i] = 0;
        D_800E00D8.unk48[i] = 0;
        D_800E00D8.unk690[i] = -1;
    }
    for (i = 0; i < 0x80; i++) {
        D_800E00D8.unk68[i] = 0xFFFF;
    }
    for (i = 0; i < 0x63; i++) {
        D_800E00D8.unk168[i] = 0;
    }
    D_800E00D8.unk710 = 0;
    D_800E00D8.unk714 = 0;
    D_800E00D8.unk794 = 0;
    for (i = 0; i < 0x20; i++) {
        D_800DFD80[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        D_800DFE98[i] = 0;
    }
    D_800DFE8C = 0;
    D_800DFE90 = 0;
    D_800DFEB8 = 0;
    D_800DFEBC = 0;
    return 0;
}
