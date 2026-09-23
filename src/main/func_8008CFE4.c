#include "ctx.h"

typedef struct OTag {
    u32 addr : 24;
    u32 len : 8;
} OTag;

typedef struct Sprt {
    u32 addr : 24;
    u32 len : 8;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    u16 x0;
    u16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    u16 w;
    u16 h;
} Sprt;

typedef struct Mode {
    u32 addr : 24;
    u32 len : 8;
    u32 code;
} Mode;

typedef struct OtBuf {
    OTag ot;
    u8 pad[0x4074];
} OtBuf;

typedef struct GfxCtx {
    u32 unk0;
    Sprt *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x4070];
    OtBuf buf[2];
} GfxCtx;

typedef struct Unk800DF898 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk800DF898;

extern GfxCtx D_800EC410;
extern Unk800DF898 D_800DF898;

void func_8008CFE4(s16 arg0) {
    Sprt *p;
    OTag *ot;

    p = D_800EC410.prim;
    ot = &D_800EC410.buf[D_800EC410.bufIdx].ot;
    *(u32 *)&p->r0 = 0x808080;
    p->len = 4;
    p->code = 0x64;
    p->clut = 0x3FDC;
    p->w = 0x18;
    p->h = 0x18;
    p->u0 = (s16)(arg0 % 5) * 24;
    p->v0 = (s16)(arg0 / 5) * 24 - 0x80;
    p->x0 = D_800DF898.unk0;
    p->y0 = D_800DF898.unk4;
    p->addr = ot->addr;
    ot->addr = (u32)p;
    p = (Sprt *)((u8 *)p + 0x14);
    ((Mode *)p)->len = 1;
    ((Mode *)p)->code = 0xE100028D;
    ((Mode *)p)->addr = ot->addr;
    ot->addr = (u32)p;
    p = (Sprt *)((u8 *)p + 8);
    D_800EC410.prim = p;
}
