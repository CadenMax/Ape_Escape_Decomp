#include "ctx.h"

typedef struct StructA {
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
    s16 unk8;
    u8 padA[2];
    u16 unkC;
    u8 padE[0xA];
    s16 unk18;
    u8 pad1A[8];
    u16 unk22;
    u8 pad24[0x42];
} StructA;

typedef struct StructB {
    u8 unk0;
    u8 pad1[0xB];
    s32 unkC;
    u8 pad10[0x10];
    u8 unk20;
    u8 pad21[0xFF];
} StructB;

typedef struct StructC {
    u8 pad0[0xB];
    u8 unkB;
} StructC;

extern StructB D_8017EBB8[];
extern StructA D_8017DB30[];
extern u8 *D_8017EB94;
extern StructC *D_8018070C;
extern void func_8012FCAC(s32, s32);

void func_80131064(u8 arg0) {
    StructB *b;
    StructA *a;
    u8 i;

    b = D_8017EBB8;
    b = &b[arg0];
    D_8018070C->unkB = D_8017EB94[b->unkC + 2];
    if (D_8017EB94[b->unkC + 2] == 0) {
        for (i = 0; i < 0x18; i++) {
            a = &D_8017DB30[i];
            if (a->unk4 == (b->unk0 & 0xF) && a->unk22 == b->unk20 && a->unk6 == arg0 && a->unkC != 0) {
                if (D_8018070C->unkB == 0) {
                    func_8012FCAC(arg0, i);
                    a->unk8 = 1;
                } else {
                    a->unk18 = 1;
                }
            }
        }
    }
    b->unkC += 3;
}
