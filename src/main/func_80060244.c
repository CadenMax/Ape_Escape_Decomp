#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u32 color;
    s16 x, y;
    u8 u, v;
    u16 clut;
    u16 w, h;
} Sprt;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    Sprt *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

extern Gfx D_800EC410;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

void func_80060244(s32 kind, s32 n) {
    s32 i;
    s32 x = 0x128;
    s32 clut;
    s32 y;
    Sprt *p = D_800EC410.prim;
    u32 *ot = (u32 *)((u8 *)&D_800EC410.buf[D_800EC410.index] + 0x4000);

    y = kind * 16 + 32;
    if (kind == 0)
        clut = 0x796B;
    else if (kind == 1)
        clut = 0x792B;
    else
        clut = 0x79AB;
    for (i = 0; i < 5; i++, x += 8) {
        if (i < n)
            p->color = 0x808080;
        else
            p->color = 0x101010;
        p->len = 4;
        ((u8 *)&p->color)[3] = 0x64;
        p->x = x;
        p->y = y;
        p->w = 8;
        p->h = 16;
        p->clut = clut;
        p->u = 0x98;
        p->v = 0xA0;
        addp(ot, p);
        p++;
    }
    D_800EC410.prim = p;
}
