#include "ctx.h"

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[0x8];
    u16 unk18;
    u8 pad1A[0x1E];
} StructA;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x12];
} StructB;

typedef struct {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[0x8];
} StructC;

typedef struct {
    u8 pad0[0x214];
    StructA *unk214;
    u8 pad218[0x10];
    StructB *unk228;
} Ctx;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Arg;

extern u8 D_800EC410[];
extern s16 D_800AFB04;
extern StructC *D_800B4E24;

s32 func_8014281C(Arg *arg0) {
    Ctx *ctx;
    StructA *a;
    StructA *b;
    StructB *c;
    u8 *base;
    s32 temp;
    s32 idx;
    s32 off;

    base = D_800EC410;
    off = 0x8000;
    ctx = (Ctx *)(base + off);
    a = &ctx->unk214[arg0->unk4];
    a->unk18 = (a->unk18 & 0xFFF0) | 1;
    c = &ctx->unk228[arg0->unk8];
    temp = c->unk2;
    if (temp == 1) {
        arg0->unk2 = 3;
        D_800AFB04 = temp;
        c = &ctx->unk228[arg0->unk10];
        b = &ctx->unk214[c->unk4];
        idx = b->unkE;
        b->unk18 |= 0x8000;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
    } else {
        arg0->unk2 = 0;
        D_800AFB04 = 0;
    }
    arg0->unk6 = 0;
    return 0;
}
