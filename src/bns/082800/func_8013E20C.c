#include "ctx.h"

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[8];
    u16 unk18;
    u8 pad1A[0x1E];
} StructA;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x14];
} StructB;

typedef struct {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[8];
} StructC;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg;

extern u8 D_800EC410[];
extern StructC *D_800B4E24;

s32 func_8013E20C(Arg *arg0) {
    u8 *base;
    StructA *a;
    StructB *b;
    s32 idx;

    base = D_800EC410;
    a = *(StructA **)(base + 0x8214) + arg0->unk4;
    if (arg0->unk2 == 0) {
        b = *(StructB **)(base + 0x8228) + arg0->unk8;
        if (b->unk2 != 0) {
            arg0->unk2 = 1;
            idx = a->unkE;
            a->unk18 = a->unk18 & 0x7FFF;
            if (idx >= 0) {
                D_800B4E24[idx].unk16 = 0xFFFF;
            }
        }
    }
    return 0;
}
