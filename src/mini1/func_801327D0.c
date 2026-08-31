#include "ctx.h"

typedef struct Elem {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    s8 unk3;
    u8 pad4[0xA];
    s8 unkE;
    u8 unkF;
} Elem;

typedef struct StructB {
    u8 unk0;
    u8 pad1[0xF];
    Elem unk10[1];
} StructB;

typedef struct StructA {
    u8 pad0[0x10];
    StructB *unk10;
    u8 pad14[0xC];
    u8 unk20;
    u8 pad21[0xFF];
} StructA;

typedef struct StructC {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x12];
    u16 unk1A;
    u8 pad1C[6];
    u16 unk22;
    u8 pad24[0x42];
} StructC;

extern StructA D_8017EBB8[];
extern StructC D_8017DB30[];
extern StructB *D_80180708;
extern Elem *D_8018070C;

extern void func_801320C0(u8);

void func_801327D0(s16 arg0, s16 arg1, s16 arg2) {
    StructA *a;
    StructC *c;
    u8 i;

    a = D_8017EBB8;
    a = &a[arg0];
    D_80180708 = a->unk10;
    D_8018070C = &a->unk10->unk10[arg1];
    D_8018070C->unk3 = arg2;
    D_8018070C->unkE = (arg2 * D_80180708->unk0) >> 7;

    for (i = 0; i < 0x18; i++) {
        c = &D_8017DB30[i];
        if (c->unk0 == 1 && c->unk1A == 0 && c->unk22 == a->unk20 && c->unk6 == arg0 && c->unk4 == arg1) {
            func_801320C0(i);
        }
    }
}
