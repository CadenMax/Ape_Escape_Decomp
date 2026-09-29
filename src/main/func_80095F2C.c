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

s32 func_80095F2C(void) {
    D_800E07EC = (D_800EC410.unk82D4 << 16) | (D_800EC410.unk82D5 & 0xFFFF);
    return 0;
}
