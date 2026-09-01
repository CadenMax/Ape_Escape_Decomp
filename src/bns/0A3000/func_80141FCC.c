#include "ctx.h"

typedef struct StructA {
    s8 unk0[0x18];
    u16 unk18;
    s8 unk1A[0x38 - 0x1A];
} StructA;

typedef struct StructB {
    s16 unk0;
    s16 unk2;
    s8 unk4[0x18 - 0x4];
} StructB;

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg0;

typedef struct UnkGlobal {
    s8 pad0[0x8214];
    StructA *unk8214;
    s8 pad8218[0x10];
    StructB *unk8228;
} UnkGlobal;

extern UnkGlobal D_800EC410;

s32 func_80141FCC(Arg0 *arg0) {
    StructA *a;
    StructB *b;
    s32 temp;

    a = D_800EC410.unk8214 + arg0->unk4;
    b = D_800EC410.unk8228 + arg0->unk8;
    temp = b->unk2;
    if (temp == 1) {
        arg0->unk2 = temp;
        a->unk18 = (a->unk18 & 0xFFF0) | 2;
    } else {
        arg0->unk2 = 0;
        a->unk18 = (a->unk18 & 0xFFF0) | 1;
    }
    arg0->unk6 = 0;
    return 0;
}
