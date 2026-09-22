#include "ctx.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 color;
    s16 x0, y0, x1, y1, x2, y2, x3, y3, x4, y4;
    u32 term;
} Line5;

typedef struct {
    u8 tag[3], len;
    u32 color;
    s16 x, y, w, h;
} Tile;

typedef struct {
    u32 flags;
    void *prim;
    u32 *ot;
} Gfx;

extern Gfx D_800EC410;

void *func_80139014(s32 x, s32 y, s32 w, s32 h) {
    void *p = D_800EC410.prim;

    ((Line5 *)p)->color = 0x8000;
    ((Line5 *)p)->len = 7;
    ((u8 *)&((Line5 *)p)->color)[3] = 0x4C;
    ((Line5 *)p)->x1 = x + w;
    ((Line5 *)p)->x2 = x + w;
    ((Line5 *)p)->term = 0x55555555;
    ((Line5 *)p)->x0 = x;
    ((Line5 *)p)->y0 = y;
    ((Line5 *)p)->x4 = x;
    ((Line5 *)p)->y4 = y;
    ((Line5 *)p)->y1 = y;
    ((Line5 *)p)->y2 = y + h;
    ((Line5 *)p)->x3 = x;
    ((Line5 *)p)->y3 = y + h;
    {
        u32 *ot = D_800EC410.ot;
        addPrim24(ot, p);
    }
    p = (Line5 *)p + 1;
    ((Tile *)p)->len = 3;
    ((Tile *)p)->color = 0;
    ((u8 *)&((Tile *)p)->color)[3] = 0x60;
    ((Tile *)p)->x = x;
    ((Tile *)p)->y = y;
    ((Tile *)p)->w = w;
    ((Tile *)p)->h = h;
    {
        u32 *ot = D_800EC410.ot;
        addPrim24(ot, p);
    }
    return D_800EC410.prim = (Tile *)p + 1;
}
