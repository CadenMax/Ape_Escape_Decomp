#include "ctx.h"

typedef struct Elem {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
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
    u8 pad21[3];
    u8 unk24;
    u8 pad25[0xFB];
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
extern s16 func_80132574(s16, s16, u16, s16);

s16 func_80133C00(s16 arg0, s16 arg1) {
    StructA *a;
    StructC *c;
    s16 i;
    s16 ret;

    a = D_8017EBB8;
    if (arg0 < 0x18 && arg1 < 0x80) {
        a += arg0;
        if (a->unk24 != 0) {
            D_80180708 = a->unk10;
            ret = D_80180708->unk0;
            D_80180708->unk0 = arg1;
            D_8018070C = (Elem *)((u8 *)a->unk10 + 0x10);
            for (i = 0; i < 0x10; i++) {
                D_8018070C->unkE = (D_8018070C->unk3 * arg1) >> 7;
                D_8018070C++;
            }
            for (i = 0; i < 0x18; i++) {
                c = &D_8017DB30[i];
                if (c->unk0 == 1 && c->unk22 == a->unk20 && c->unk1A == 0 && c->unk6 == arg0) {
                    func_801320C0(i);
                }
            }
        } else {
            ret = -1;
        }
    } else {
        ret = -1;
    }
    return ret;
}

s16 func_80133DAC(s16 arg0, u16 arg1, s16 arg2, s16 arg3) {
    StructA *a;
    s16 ret;

    a = D_8017EBB8;
    a += arg0;
    if (a->unk24 != 0) {
        ret = func_80132574(arg0, arg3, arg1, arg2);
    } else {
        ret = -1;
    }
    return ret;
}
