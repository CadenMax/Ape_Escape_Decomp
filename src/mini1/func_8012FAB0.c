#include "ctx.h"

typedef struct StructA {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 pad0E[0xA];
    u16 unk18;
    u16 unk1A;
    u8 pad1C[6];
    u16 unk22;
    u8 pad24[0x42];
} StructA;

typedef struct StructB {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3[9];
    s32 unkC;
    u8 pad10[0x10];
    u8 unk20;
    u8 pad21[0xFF];
} StructB;

extern StructA D_8017DB30[];
extern StructB D_8017EBB8[];
extern void func_8012FCAC(s32, s32);

u8 func_8012FAB0(u8 arg0) {
    StructB *b;
    StructA *a;
    u8 i;

    b = D_8017EBB8;
    b = &b[arg0];
    for (i = 0; i < 0x18; i++) {
        a = &D_8017DB30[i];
        if (a->unk0 == 1 && a->unk1A == 0 && a->unk6 == arg0 &&
            a->unk22 == b->unk20 && a->unk4 == (b->unk0 & 0xF) &&
            a->unk2 == b->unk2) {
            if (a->unkC != 0) {
                if (a->unk18 == 0) {
                    a->unk8 = a->unk0;
                } else {
                    a->unk18 = 0;
                }
            } else {
                a->unk8 = a->unk0;
                a->unk18 = 0;
            }
            func_8012FCAC(arg0, i);
        }
    }
    b->unkC += 3;
    return arg0;
}
