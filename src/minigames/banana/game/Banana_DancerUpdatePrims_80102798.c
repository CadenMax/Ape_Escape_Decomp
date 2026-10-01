#include "ctx.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

typedef struct {
    s16 x, y;
} Pos;

typedef struct {
    PolyFT4 prims[2][6];
    Pos pos[6];
    Pos off[6];
} Obj;

#define SETQ(p, k, w, h)                                  \
    (p)->x0 = o->pos[k].x + o->off[k].x;                  \
    (p)->y0 = o->pos[k].y + o->off[k].y;                  \
    (p)->x1 = o->pos[k].x + o->off[k].x + (w);            \
    (p)->y1 = o->pos[k].y + o->off[k].y;                  \
    (p)->x2 = o->pos[k].x + o->off[k].x;                  \
    (p)->y2 = o->pos[k].y + o->off[k].y + (h);            \
    (p)->x3 = o->pos[k].x + o->off[k].x + (w);            \
    (p)->y3 = o->pos[k].y + o->off[k].y + (h)

void Banana_DancerUpdatePrims_80102798(Obj *o, s32 idx) {
    PolyFT4 *p;
    PolyFT4 *b;

    b = (PolyFT4 *)(idx * 0xF0 + (s32)o);
    p = &b[3];
    SETQ(p, 3, 0x3A, 0x2F);
    p = &b[2];
    SETQ(p, 2, 0x2C, 0x26);
    p = &b[1];
    SETQ(p, 1, 0x14, 0x17);
    p = &b[0];
    SETQ(p, 0, 0x14, 0x15);
    p = &b[4];
    SETQ(p, 4, 0x1E, 0x1E);
    b += 5; p = b;
    SETQ(p, 5, 0x1E, 0x1E);
}
