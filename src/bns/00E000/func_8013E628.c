#include "ctx.h"

typedef struct {
    u8 draw[0x70];
    u32 ot[0x1000];
    u8 pad[8];
} DrawBuf;

typedef struct {
    u32 unk0;
    u8 *prim;
    s32 unk8;
    s32 idx;
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    u8 taD_8013F5C4[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    s16 unkA;
    u16 unkC;
    s16 unkE;
    s16 unk10;
    u8 unk12;
    u8 pad13;
    u8 unk14;
    u8 pad15;
} Item;

typedef struct {
    u8 u;
    u8 pad1;
    u8 v;
    u8 pad3;
    s16 w;
} Glyph;

extern GfxCtx D_800EC410;
extern Item D_8013F484[];
extern Glyph D_8013F5C4[];
extern u16 D_8013F614[];
extern s32 D_8013F2B8;
extern s16 D_8013AF7E;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

s32 func_8013E628(void) {
    s32 d[3];
    Sprt *p;
    s32 i, j, n, x;
    s16 v;

    p = (Sprt *)D_800EC410.prim;
    for (i = 0; i < 12; i++) {
        if (D_8013F484[i].unk0 == D_8013F2B8 && D_8013AF7E == 0x1D) {
            p->len = 4;
            p->code = 0x65;
        } else {
            p->len = 4;
            p->code = 0x64;
            p->r0 = 0x30;
            p->g0 = 0x30;
            p->b0 = 0x30;
        }
        p->clut = (D_8013F484[i].unk8 << 6) | ((D_8013F484[i].unk6 >> 4) & 0x3F);
        p->x0 = D_8013F484[i].unkA;
        if (D_8013F484[i].unk0 == 0) {
            p->y0 = D_8013F484[i].unkC + 3;
            p->w = D_8013F5C4[12].w;
            p->h = 9;
            p->u0 = D_8013F484[i].unk12 + D_8013F5C4[12].u;
            p->v0 = D_8013F484[i].unk14 + D_8013F5C4[12].v;
        } else {
            p->y0 = D_8013F484[i].unkC;
            p->w = D_8013F5C4[10].w;
            p->h = 0xF;
            p->u0 = D_8013F484[i].unk12 + D_8013F5C4[10].u;
            p->v0 = D_8013F484[i].unk14 + D_8013F5C4[10].v;
        }
        p->y0 += 0x10;
        addp(&D_800EC410.buf[D_800EC410.idx].ot[0], p);
        p++;
        v = D_8013F614[i];
        if (i == 1) {
            v--;
        }
        d[0] = (s16)(v % 10);
        if (d[0] == 0) {
            d[0] = 10;
        }
        d[0]--;
        d[1] = (s16)((s16)(v % 100) / 10);
        if (d[1] == 0) {
            d[1] = 10;
        }
        d[1]--;
        d[2] = (s16)(v / 100);
        if (d[2] == 0) {
            d[2] = 10;
        }
        d[2]--;
        if (i == 0 || i == 6) {
            n = 3;
            x = D_8013F484[i].unkA + 0x34;
        } else {
            n = 2;
            x = D_8013F484[i].unkA + 0x26;
        }
        for (j = 0; j < n; j++) {
            if (D_8013F484[i].unk0 == D_8013F2B8 && D_8013AF7E == 0x1D) {
                p->len = 4;
                p->code = 0x65;
            } else {
                p->len = 4;
                p->code = 0x64;
                p->r0 = 0x30;
                p->g0 = 0x30;
                p->b0 = 0x30;
            }
            p->clut = (D_8013F484[i].unk8 << 6) | ((D_8013F484[i].unk6 >> 4) & 0x3F);
            p->x0 = x - D_8013F5C4[d[j]].w;
            p->y0 = D_8013F484[i].unkC + 0x10;
            p->w = D_8013F5C4[d[j]].w;
            p->h = 0xF;
            p->u0 = D_8013F484[i].unk12 + D_8013F5C4[d[j]].u;
            p->v0 = D_8013F484[i].unk14 + D_8013F5C4[d[j]].v;
            addp(&D_800EC410.buf[D_800EC410.idx].ot[0], p);
            p++;
            { s32 t = x - 2; x = t - D_8013F5C4[d[j]].w; }
        }
    }
    ((u8 *)p)[3] = 1;
    ((u32 *)p)[1] = 0xE1000209;
    addp(&D_800EC410.buf[D_800EC410.idx].ot[0], p);
    p = (Sprt *)((u8 *)p + 8);
    D_800EC410.prim = (u8 *)p;
    return 0;
}
