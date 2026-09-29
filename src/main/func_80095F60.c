#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    u32 unkC;
    s32 unk10;
    u32 unk14;
    u8 pad18[0x10];
    u8 unk28[0x20];
    u8 unk48[0x20];
    u16 unk68[0x80];
    u8 pad168[0x2F4 - 0x168];
    u8 unk2F4[0x2F0];
    s32 unk5E4[0x20];
    s32 unk664;
    s32 unk668;
    s32 unk66C[8];
    s32 unk68C;
    s32 unk690[0x20];
    u16 unk710;
    u8 pad712[2];
    u32 unk714;
    s32 unk718;
    u8 pad71C[0x7A0 - 0x71C];
} UnkE00D8;

typedef struct {
    u8 pad0[0x180];
    UnkE00D8 slot[1];
} UnkE1940;

typedef struct {
    u8 pad0[0x8140];
    u8 unk8140;
    u8 pad8141;
    u16 unk8142;
    u16 unk8144;
    u8 pad8146[0x815C - 0x8146];
    u16 unk815C;
    u16 unk815E;
    u16 unk8160;
    u8 pad8162[0x8170 - 0x8162];
    u16 unk8170;
    u16 unk8172;
    u8 pad8174[0x82D4 - 0x8174];
    s8 unk82D4;
    s8 unk82D5;
} Big;

typedef struct {
    u8 pad0[0x88];
    s32 unk88;
    u8 pad8C[0xA1 - 0x8C];
    u8 unkA1;
    u8 unkA2;
    u8 padA3;
    s32 unkA4;
} F51E0;

typedef struct {
    u16 pad;
    u16 lo : 8;
    u16 hi : 8;
} BF;

typedef struct {
    s32 a;
    s32 b;
} Pair;

extern UnkE00D8 D_800E00D8;
extern UnkE1940 D_800E1940;
extern s16 D_800E3946;
extern Big D_800EC410;
extern F51E0 D_800F51E0_gadgets;
extern s8 D_800EC392_heldGadget;
extern s32 D_800E07EC;
extern u8 D_800DF8E0[];
extern u8 D_800DFD30_levelStatus[];
extern u8 D_800DFD58[];
extern s32 D_800DFE00[];
extern u16 D_800DFC30[];
extern s32 D_800DFD80[];
extern s32 D_800DFE98[];
extern s32 D_800DFE8C;
extern s32 D_800DFE90;
extern s32 D_800DFEB8;
extern s32 D_800DFEBC;

extern void func_8008658C(Pair *);
extern void Sound_SetVolume_800863BC(Pair);
extern void Gadget_Switch_8007ACC4(s32, s32);
extern u16 func_80084AD4(void);

s32 func_80095F60(void) {
    Pair t;
    s32 i;
    u8 *dst;

    D_800E00D8 = D_800E1940.slot[D_800E3946];
    D_800EC410.unk8144 = D_800E00D8.unk2 & 0xFF;
    D_800EC410.unk8170 = (D_800E00D8.unk2 >> 8) & 0xFF;
    D_800F51E0_gadgets.unkA4 = D_800E00D8.unk4;
    D_800F51E0_gadgets.unk88 = D_800E00D8.unk8;
    D_800F51E0_gadgets.unkA1 = D_800E00D8.unkC >> 8;
    D_800F51E0_gadgets.unkA2 = D_800E00D8.unkC;
    D_800EC410.unk815C = (D_800E00D8.unk10 >> 8) & 0xFF;
    D_800EC410.unk815E = D_800E00D8.unk10 & 0xFF;
    Gadget_Switch_8007ACC4((D_800E00D8.unkC >> 16) & 0xFF, -1);
    if (D_800E00D8.unk14 & 1) {
        D_800EC410.unk8142 = 1;
    } else {
        D_800EC410.unk8142 = 0;
    }
    if (D_800E00D8.unk14 & 2) {
        D_800EC410.unk8140 = 1;
    } else {
        D_800EC410.unk8140 = 0;
    }
    t.a = (D_800E00D8.unk14 >> 16) & 0xFF;
    t.b = D_800E00D8.unk14 >> 24;
    Sound_SetVolume_800863BC(t);
    D_800EC410.unk8160 = D_800E00D8.unk710;
    D_800EC410.unk82D4 = D_800E00D8.unk714 >> 16;
    D_800EC410.unk82D5 = D_800E00D8.unk714;
    dst = D_800DF8E0;
    for (i = 0; i < 0x2F0; i++) {
        dst[i] = D_800E00D8.unk2F4[i];
    }
    for (i = 0; i < 0x20; i++) {
        D_800DFD30_levelStatus[i] = D_800E00D8.unk28[i];
        D_800DFD58[i] = D_800E00D8.unk48[i];
        D_800DFE00[i] = D_800E00D8.unk690[i];
    }
    for (i = 0; i < 0x80; i++) {
        D_800DFC30[i] = D_800E00D8.unk68[i];
    }
    for (i = 0; i < 0x20; i++) {
        D_800DFD80[i] = D_800E00D8.unk5E4[i];
    }
    for (i = 0; i < 8; i++) {
        D_800DFE98[i] = D_800E00D8.unk66C[i];
    }
    D_800DFE8C = D_800E00D8.unk664;
    D_800DFE90 = D_800E00D8.unk668;
    D_800DFEB8 = D_800E00D8.unk68C;
    D_800DFEBC = D_800E00D8.unk718;
    D_800EC410.unk8172 = func_80084AD4();
    if (D_800DFE90 & 0x10) {
        D_800EC410.unk8172 += 5;
    }
    if (D_800DFE90 & 0x1000) {
        D_800EC410.unk8172 += 5;
    }
    return 0;
}
