#include "ctx.h"

typedef struct StructF {
    u8 unk0[0xE];
    u8 unkE;
    u8 unkF;
} StructF;

typedef struct StructG {
    u8 unk0[0x10];
    StructF unk10[1];
} StructG;

typedef struct StructE {
    u8 unk0[0x20];
    s32 unk20;
} StructE;

typedef struct StructA {
    u8 unk0[4];
    u16 unk4;
    u16 unk6;
    u8 unk8[0x12];
    u16 unk1A;
    u8 unk1C[0xC];
    s16 unk28;
    u8 unk2A[0x3C];
} StructA;

typedef struct StructB {
    u8 unk0[0x10];
    StructG *unk10;
    u8 unk14[0xC];
    u8 unk20;
    u8 unk21[0xFF];
} StructB;

typedef struct StructC {
    s32 unk0;
    StructE *unk4;
    s32 unk8;
} StructC;

extern StructA D_8017DB30[];
extern StructB D_8017EBB8[];
extern StructC D_8017E4C0[];
extern StructE *D_8017EBB0;
extern StructF *D_8018070C;
extern s16 *D_8017EBB4;
extern s16 func_80132224(s32 arg0, s32 arg1);

void func_801320C0(u8 arg0) {
    StructA *tblA;
    StructA *a;
    StructB *b;
    s32 off;

    b = D_8017EBB8;
    tblA = D_8017DB30;
    a = &tblA[arg0];
    b = &b[a->unk6];
    if (a->unk1A != 0) {
        D_8017EBB0 = D_8017E4C0[b->unk20].unk4;
        D_8018070C = &((StructG *)((u8 *)D_8017E4C0[b->unk20].unk4 + D_8017EBB0->unk20))->unk10[a->unk4];
    } else {
        D_8018070C = &b->unk10->unk10[a->unk4];
    }
    D_8017DB30[arg0].unk28 = D_8018070C->unkE;
    off = arg0 * 16;
    *(s16 *)((u8 *)D_8017EBB4 + off) = func_80132224(arg0, 0);
    *(s16 *)((u8 *)D_8017EBB4 + off + 2) = func_80132224(arg0, 1);
}
