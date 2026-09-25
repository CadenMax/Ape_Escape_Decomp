#include "ctx.h"

typedef struct CVec {
    u8 r;
    u8 g;
    u8 b;
    u8 cd;
} __attribute__((aligned(4))) CVec;

typedef struct OTag {
    u32 addr : 24;
    u32 len : 8;
} OTag;

typedef struct PolyFT4 {
    u32 addr : 24;
    u32 len : 8;
    CVec c;
    u16 x0;
    u16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    u16 x1;
    u16 y1;
    u8 u1;
    u8 v1;
    u16 tpage;
    u16 x2;
    u16 y2;
    u8 u2;
    u8 v2;
    u16 pad0;
    u16 x3;
    u16 y3;
    u8 u3;
    u8 v3;
    u16 pad1;
} PolyFT4;

typedef struct Sprt {
    u32 addr : 24;
    u32 len : 8;
    CVec c;
    u16 x0;
    u16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    u16 w;
    u16 h;
} Sprt;

typedef struct OtBuf {
    OTag ot;
    u8 pad[0x4074];
} OtBuf;

typedef struct GfxCtx {
    u32 unk0;
    void *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x4070];
    OtBuf buf[2];
} GfxCtx;

typedef struct Unk800DF898 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    s32 unk8;
    s32 unkC;
    s32 pad10[4];
    CVec unk20;
} Unk800DF898;

typedef struct Glyph {
    u8 u;
    u8 w;
} Glyph;

extern GfxCtx D_800EC410;
extern Unk800DF898 D_800DF898;
extern s32 D_800DF8BC;
extern u16 D_800DF8C0;
extern Glyph D_800B3450[];

void func_8008C514(s32 ch) {
    OTag *ot;
    Sprt *s;
    PolyFT4 *p;
    u16 x;
    u16 y;
    s16 w;
    s32 v;
    s32 h;
    s32 row;

    ot = &D_800EC410.buf[D_800EC410.bufIdx].ot;
    if (D_800DF8BC < 4) {
        s = D_800EC410.prim;
        if (ch != 0) {
            CVec cc; CVec *col;
            col = &D_800DF898.unk20;
            cc = *col;
            s->len = 4;
            s->c = cc;
            s->c.cd = 0x64;
            s->x0 = D_800DF898.unk0 + D_800DF898.unk8;
            s->y0 = D_800DF898.unk4 + D_800DF898.unkC * 8;
            s->u0 = (ch % 32) * 8;
            s->v0 = (ch / 32) * 8;
            s->clut = ((D_800DF8BC + 0x1F1) << 6) | 0x3F;
            s->w = 8;
            s->h = 8;
            s->addr = ot->addr;
            ot->addr = (u32)s;
            s++;
            D_800DF898.unk8 += 8;
        } else {
            D_800DF898.unk8 += 8;
        }
        D_800EC410.prim = s;
    } else {
        x = D_800DF898.unk0 + D_800DF898.unk8;
        p = D_800EC410.prim;
        y = D_800DF898.unk4 + D_800DF898.unkC * 8;
        w = D_800B3450[ch].w;
        row = (ch >= 0x4F) + (ch >= 0x34);
        h = 16;
        if (ch >= 0x1C) {
            v = row * 16 + 0x50;
        } else {
            v = (row * 16) | 0x40;
        }
        { CVec *col = &D_800DF898.unk20;
        p->c = *col; }
        p->len = 9;
        p->c.cd = 0x2C;
        p->x0 = x;
        p->y0 = y;
        p->x1 = x + w;
        p->y1 = y;
        p->x2 = x;
        p->y2 = y + h;
        p->x3 = x + w;
        p->y3 = y + h;
        p->u0 = D_800B3450[ch].u;
        p->v0 = v;
        p->u1 = D_800B3450[ch].u + w;
        p->v1 = v;
        p->u2 = D_800B3450[ch].u;
        p->v2 = v + h;
        p->u3 = D_800B3450[ch].u + w;
        p->v3 = v + h;
        p->clut = 0x7D7F;
        p->tpage = D_800DF8C0;
        p->addr = ot->addr;
        ot->addr = (u32)p;
        D_800DF898.unk8 += D_800B3450[ch].w;
        p++;
        D_800EC410.prim = p;
    }
}
