#include "ctx.h"

typedef struct {
    u8 pad0[2];
    u16 unk2;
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
    u8 unk714;
    u8 pad715;
    u16 unk716;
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
    u8 unk815E;
    u8 pad815F;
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
    u8 a; u8 pa[3];
    u8 b; u8 pb[3];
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

extern s32 func_8008658C(Pair *);

s32 func_80095E24(void) {
    Pair t;
    s32 m;

    D_800E00D8.unk14 = 0;
    func_8008658C(&t);
    m = 0xFF0000;
    D_800E00D8.unk14 |= (t.a << 16) & m;
    D_800E00D8.unk14 |= (u8)t.b << 24;
    if (D_800EC410.unk8142 != 0) {
        D_800E00D8.unk14 |= 1;
    }
    if (D_800EC410.unk8140 != 0) {
        D_800E00D8.unk14 |= 2;
    }
    D_800E00D8.unk2 = D_800EC410.unk8144 | (D_800EC410.unk8170 << 8);
    D_800E00D8.unk4 = D_800F51E0_gadgets.unkA4;
    D_800E00D8.unk8 = D_800F51E0_gadgets.unk88;
    D_800E00D8.unkC = ((D_800EC392_heldGadget << 16) & m) | (D_800F51E0_gadgets.unkA1 << 8) | D_800F51E0_gadgets.unkA2;
    D_800E00D8.unk10 = ((D_800EC410.unk815C << 8) & 0xFF00) | D_800EC410.unk815E;
    return 0;
}
