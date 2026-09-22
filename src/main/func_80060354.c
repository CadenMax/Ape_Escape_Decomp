#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
} Sprt8;

typedef struct {
    u8 tag[3], len;
    u32 mode;
} DrMode;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    Sprt8 *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

extern Gfx D_800EC410;

void func_80060354(s32 x, s32 y, s32 w, s32 h) {
    s32 i, j;
    s32 u, v;
    Sprt8 *p = D_800EC410.prim;
    u32 *ot = (u32 *)((u8 *)&D_800EC410.buf[D_800EC410.index] + 0x4000);

    for (j = 0; j < h; j += 8) {
        for (i = 0; i < w; i += 8) {
            p->len = 3;
            p->code = 0x77;
            p->x = x + i;
            p->y = y + j;
            p->clut = 0x77AB;
            if (i == 0)
                u = 0x80;
            else if (i + 8 >= w)
                u = 0x90;
            else
                u = 0x88;
            p->u = u;
            if (j == 0)
                v = 0xA0;
            else if (j + 8 >= h)
                v = 0xB0;
            else
                v = 0xA8;
            p->v = v;
            addPrim24m(ot, p);
            p++;
        }
    }
    ((DrMode *)p)->len = 1;
    ((DrMode *)p)->mode = 0xE100025A;
    addPrim24m(ot, p);
    p = (Sprt8 *)((DrMode *)p + 1);
    D_800EC410.prim = p;
}
