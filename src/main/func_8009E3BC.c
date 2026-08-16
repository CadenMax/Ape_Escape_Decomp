#include "ctx.h"

typedef struct UnkE08B0 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 pad0E[0x18 - 0xE];
    u16 unk18;
    u16 unk1A;
    u8 pad1C[0x22 - 0x1C];
    u16 unk22;
    u8 pad24[0x66 - 0x24];
} UnkE08B0;

typedef struct Unk5B80 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3[0xC - 3];
    s32 unkC;
    u8 pad10[0x20 - 0x10];
    u8 unk20;
    u8 pad21[0x120 - 0x21];
} Unk5B80;

extern UnkE08B0 D_800E08B0[];
extern Unk5B80 D_800F5B80[];

extern void func_8009E5B8(u8, u8);

u8 func_8009E3BC(u8 arg0) {
    Unk5B80 *p;
    UnkE08B0 *e;
    u16 i;

    p = D_800F5B80;
    p = &p[arg0];
    for (i = 0; i < 0x18; i++) {
        e = &D_800E08B0[i];
        if (e->unk0 == 1 && e->unk1A == 0 && e->unk6 == arg0 && e->unk22 == p->unk20 &&
            e->unk4 == (p->unk0 & 0xF) && e->unk2 == p->unk2) {
            if (e->unkC != 0) {
                if (e->unk18 != 0) {
                    e->unk18 = 0;
                } else {
                    e->unk8 = e->unk0;
                }
            } else {
                e->unk8 = e->unk0;
                e->unk18 = 0;
            }
            func_8009E5B8(arg0, (u8) i);
        }
    }
    p->unkC += 3;
    return arg0;
}
