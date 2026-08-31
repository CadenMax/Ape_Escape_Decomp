#include "ctx.h"

typedef struct StructA {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 padE[0xC];
    u16 unk1A;
    u8 pad1C[6];
    u16 unk22;
    u8 pad24[0x1A];
    u16 unk3E;
    u8 pad40[0x26];
} StructA;

typedef struct StructB {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 pad6[6];
    s32 unkC;
    u8 pad10[0x10];
    u8 unk20;
    u8 pad21[0xFF];
} StructB;

extern StructA D_8017DB30[];
extern StructB D_8017EBB8[];
extern void func_8012FCAC(s32, s32);

u8 func_8012F8F8(u8 arg0) {
    StructB *b;
    StructA *a;
    u32 mask;
    u32 mask2;
    u8 i;

    mask = 0;
    mask2 = 0;
    b = D_8017EBB8;
    b = &b[arg0];

    for (i = 0; i < 0x18; i++) {
        a = &D_8017DB30[i];
        if (a->unk0 == 1 && a->unk1A == 1 && a->unk22 == b->unk20 && a->unk3E == b->unk5 && a->unk2 == b->unk2 && a->unkC == 1) {
            if (a->unk6 == arg0) {
                mask |= 1 << i;
            } else {
                mask2 |= 1 << i;
            }
        }
    }

    i = 0;
    if (mask == 0) {
        mask = mask2;
    }

    for (; i < 0x18; i++) {
        if (mask & (1 << i)) {
            func_8012FCAC(arg0, i);
            D_8017DB30[i].unk8 = 1;
        }
    }

    b->unkC += 4;
    return i;
}
