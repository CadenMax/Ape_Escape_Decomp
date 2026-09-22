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

typedef struct {
    u8 u;
    u8 v;
} UV;

extern GfxCtx D_800EC410;
extern Unk800DF898 D_800DF898;
extern s16 D_800B357C[][12];
extern UV D_800B3510[];

void func_8008CD60(s16 msg) {
    Sprt *p;
    OTag *ot;
    s32 x;
    s16 j;
    s16 ch;
    s32 w;
    s32 h;
    Mode *m;

    x = 0;
    p = D_800EC410.prim;
    ot = &D_800EC410.buf[D_800EC410.bufIdx].ot;
    for (j = 0; D_800B357C[msg][j] >= 0; j++) {
        ch = D_800B357C[msg][j];
        *(u32 *)&p->r0 = 0x808080;
        p->len = 4;
        p->code = 0x64;
        if (ch < 0x1E) {
            if (ch == 0x15) {
                w = 0x20;
                h = 0x10;
            } else {
                h = 0x18;
                w = h;
            }
            p->clut = 0x3C9C;
        } else {
            h = 0x10;
            w = h;
            p->clut = 0x1874;
        }
        p->u0 = D_800B3510[ch].u;
        p->v0 = D_800B3510[ch].v;
        if (ch == 0x15) {
            p->w = w;
            p->h = h;
            p->x0 = D_800DF898.unk0 + x;
            p->y0 = D_800DF898.unk4 + 8;
        } else {
            p->w = w;
            p->h = h;
            p->x0 = D_800DF898.unk0 + x;
            p->y0 = D_800DF898.unk4;
        }
        p->addr = ot->addr;
        ot->addr = (u32)p;
        p++;
        if (ch != 0x31) {
            x += w;
        }
    }
    m = (Mode *)p;
    if (msg < 7) {
        m->len = 1;
        m->code = 0xE1000298;
    } else {
        m->len = 1;
        m->code = 0xE100020D;
    }
    m->addr = ot->addr;
    ot->addr = (u32)m;
    m++;
    D_800EC410.prim = (Sprt *)m;
}
