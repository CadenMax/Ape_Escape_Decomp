#include "ctx.h"

typedef struct StructF5B80 {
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
} StructF5B80;

typedef struct StructE08B0 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 padE[6];
    u16 unk1A;
    u16 pad1C[3];
    u16 unk22;
    u16 pad24[13];
    u16 unk3E;
    u16 pad40[0x13];
} StructE08B0;

extern StructF5B80 D_800F5B80[];
extern StructE08B0 D_800E08B0[];
extern void func_8009E5B8(u8, u8);

u8 func_8009E204(u8 arg0) {
    StructF5B80 *p;
    StructE08B0 *e;
    u32 selfMask;
    u32 otherMask;
    u16 i;

    selfMask = 0;
    otherMask = 0;
    p = D_800F5B80;
    p = &p[arg0];
    for (i = 0; i < 0x18; i++) {
        e = &D_800E08B0[i];
        if (e->unk0 == 1 && e->unk1A == 1 && e->unk22 == p->unk20 &&
            e->unk3E == p->unk5 && e->unk2 == p->unk2 && e->unkC == 1) {
            if (e->unk6 == arg0) {
                selfMask |= 1 << i;
            } else {
                otherMask |= 1 << i;
            }
        }
    }
    i = 0;
    if (selfMask == 0) {
        selfMask = otherMask;
    }
    for (; i < 0x18; i++) {
        if (selfMask & (1 << i)) {
            func_8009E5B8(arg0, (u8) i);
            D_800E08B0[i].unk8 = 1;
        }
    }
    p->unkC += 4;
    return (u8) i;
}
