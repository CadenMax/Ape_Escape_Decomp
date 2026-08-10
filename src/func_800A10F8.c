#include "ctx.h"

typedef struct StructE08B0 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x12];
    u16 unk1A;
    u8 pad1C[6];
    u16 unk22;
    u8 pad24[0x42];
} StructE08B0;

typedef struct StructB4EA0 {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0xA];
    u8 unkE;
} StructB4EA0;

typedef struct StructF5B80 {
    u8 pad0[0x10];
    u8 *unk10;
    u8 pad14[0xC];
    u8 unk20;
    u8 pad21[0xFF];
} StructF5B80;

extern StructF5B80 D_800F5B80[];
extern StructE08B0 D_800E08B0[];
extern u8 *D_800B4EA4;
extern StructB4EA0 *D_800B4EA0;

extern void func_800A09E0(u16, StructE08B0 *);

void func_800A10F8(s16 arg0, s16 arg1, s16 arg2) {
    StructF5B80 *sp;
    u32 base;
    StructE08B0 *ep;
    u16 i;
    u16 state;

    sp = D_800F5B80;
    sp += arg0;
    base = (u32) D_800E08B0;
    D_800B4EA4 = sp->unk10;
    D_800B4EA0 = (StructB4EA0 *) (sp->unk10 + (arg1 * 0x10 + 0x10));
    D_800B4EA0->unk3 = arg2;
    D_800B4EA0->unkE = (arg2 * *D_800B4EA4) >> 7;
    i = 0;
    state = 1;
    for (; i < 0x18; i++) {
        ep = (StructE08B0 *) (i * sizeof(StructE08B0) + base);
        if (ep->unk0 == state && ep->unk1A == 0 && ep->unk22 == sp->unk20 &&
            ep->unk6 == arg0 && ep->unk4 == arg1) {
            func_800A09E0(i, ep);
        }
    }
}
