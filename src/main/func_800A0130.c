#include "ctx.h"

typedef struct StructF5B80 {
    u8 unk0;
    u8 pad1[0xB];
    s32 unkC;
    u8 pad10[0x10];
    u8 unk20;
    u8 pad21[0xFF];
} StructF5B80;

typedef struct StructE08B0 {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x1A];
    u16 unk22;
    u8 pad24[0x12];
    s8 unk36;
    u8 pad37[1];
    u16 unk38;
    u8 unk3A;
    u8 pad3B[5];
    u8 unk40;
    u8 pad41[0x25];
} StructE08B0;

typedef struct StructE1934 {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xA];
} StructE1934;

typedef struct StructB4EA0 {
    u8 pad0[0xA];
    u8 unkA;
} StructB4EA0;

extern StructF5B80 D_800F5B80[];
extern StructE08B0 D_800E08B0[];
extern StructE1934 *D_800E1934;
extern StructB4EA0 *D_800B4EA0;
extern u8 *D_800E1914;

extern s16 func_8009E674(s32, s32, s32, s32, s32);

void func_800A0130(u8 arg0) {
    StructF5B80 *sp;
    StructE08B0 *ep;
    StructE1934 *tp;
    s16 res;
    u16 i;

    sp = D_800F5B80;
    sp += arg0;
    D_800B4EA0->unkA = D_800E1914[sp->unkC + 1];
    for (i = 0; i < 0x18; i++) {
        ep = D_800E08B0 + i;
        if (ep->unk4 == (sp->unk0 & 0xF) && ep->unk22 == sp->unk20 &&
            ep->unk6 == arg0 && ep->unk0 == 1) {
            res = func_8009E674(ep->unk40, ep->unk2, ep->unk36,
                                D_800B4EA0->unkA, ep->unk3A);
            tp = D_800E1934;
            tp += i;
            tp->unk4 = res;
            ep->unk38 = D_800E1914[sp->unkC + 1];
        }
    }
    sp->unkC += 2;
}
