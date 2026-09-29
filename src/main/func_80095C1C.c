#include "ctx.h"

typedef struct {
    s16 unk0;
    u8 pad2[0x26];
    u8 unk28[0x20];
    u8 unk48[0x20];
    u16 unk68[0x80];
    u8 pad168[0x2F4 - 0x168];
    u8 unk2F4[0x2F0];
    u8 pad5E4[0x664 - 0x5E4];
    s32 unk664;
    s32 unk668;
    s32 unk66C[8];
    s32 unk68C;
    s32 unk690[0x20];
    s32 unk710;
    u8 pad714[4];
    s32 unk718;
} UnkE00D8;

typedef struct {
    u8 pad0[0x812C];
    u16 unk812C;
    u8 pad812E[0x8160 - 0x812E];
    u16 unk8160;
} UnkEC410;

extern UnkE00D8 D_800E00D8;
extern UnkEC410 D_800EC410;
extern u16 D_800DFC30[];
extern s32 D_800DFE90;
extern s32 D_800DFE00[];
extern u8 D_800DF8E0[];
extern u8 D_800DFD30_levelStatus[];
extern u8 D_800DFD58[];
extern s32 D_800DFE98[];
extern s32 D_800DFE8C;
extern s32 D_800DFEB8;
extern s32 D_800DFEBC;

extern s32 Stage_IsTimed_80097758(void);
extern s32 Level_FirstRoom_8009772C(s32);
extern void func_80095E24(void);
extern void func_80095DCC(void);

s32 func_80095C1C(void) {
    s32 i;
    u8 *src;

    D_800E00D8.unk0 = Level_FirstRoom_8009772C(D_800EC410.unk812C);
    D_800E00D8.unk710 = D_800EC410.unk8160;
    func_80095E24();

    D_800E00D8.unk668 = D_800DFE90;
    for (i = 0; i < 0x80; i++) {
        D_800E00D8.unk68[i] = D_800DFC30[i];
    }

    if (Stage_IsTimed_80097758() != 0) {
        for (i = 0; i < 0x20; i++) {
            D_800E00D8.unk690[i] = D_800DFE00[i];
        }
        return 0;
    }

    func_80095DCC();
    src = D_800DF8E0;
    for (i = 0; i < 0x2F0; i++) {
        D_800E00D8.unk2F4[i] = src[i];
    }
    for (i = 0; i < 0x20; i++) {
        D_800E00D8.unk28[i] = D_800DFD30_levelStatus[i];
        D_800E00D8.unk48[i] = D_800DFD58[i];
    }
    for (i = 0; i < 8; i++) {
        D_800E00D8.unk66C[i] = D_800DFE98[i];
    }
    D_800E00D8.unk664 = D_800DFE8C;
    D_800E00D8.unk68C = D_800DFEB8;
    D_800E00D8.unk718 = D_800DFEBC;
    return 0;
}
