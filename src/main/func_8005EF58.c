#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} F4;

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} F4T;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    void *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

typedef struct {
    s8 v[40][4];
    u8 pad[0x170 - 0xA0];
    u32 unk170;
    u8 pad174[0x1A4 - 0x174];
    s32 unk1A4;
} Unk53E0;

extern Gfx D_800EC410;
extern F4 *D_800EC414;
extern Unk53E0 D_800E53E0;

#define QUAD(X, Y, R) { \
    p->len = 5; p->code = 0x28; p->r = R; p->g = 0; p->b = 0; \
    p->x0 = X; p->y0 = Y; p->x1 = X + 3; p->y1 = Y; \
    p->x2 = X; p->y2 = Y + 3; p->x3 = X + 3; p->y3 = Y + 3; \
    addp(ot, p); p++; }

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void func_8005EF58(void) {
    F4 *p;
    u32 *ot;
    s8 *e;
    s32 x0, y0, x1, y1;
    s32 v;
    s32 g, b;

    p = D_800EC410.prim;
    x0 = D_800E53E0.v[D_800E53E0.unk170][2];
    x1 = D_800E53E0.v[D_800E53E0.unk170][0];
    y0 = -D_800E53E0.v[D_800E53E0.unk170][3];
    y1 = -D_800E53E0.v[D_800E53E0.unk170][1];
    ot = D_800EC410.buf[D_800EC410.index].ot;
    x0 /= 8;
    y0 /= 8;
    x1 /= 8;
    y1 /= 8;
    v = D_800E53E0.unk1A4 / 128;
    v = (v < -0x7F) ? -0x7F : ((v >= 0x80) ? 0x7F : v);
    if (v > 0) {
        g = v * 2;
        b = 0;
    } else {
        g = 0;
        b = -v * 2;
    }

    QUAD(x0 + 0xD7, y0 + 0x19, 0xFF);
    QUAD(x1 + 0xFB, y1 + 0x19, 0xFF);

    e = D_800E53E0.v[(D_800E53E0.unk170 + 0x27) % 40];
    x0 = e[2];
    x1 = e[0];
    y0 = -e[3];
    y1 = -e[1];
    x0 /= 8;
    y0 /= 8;
    x1 /= 8;
    y1 /= 8;
    QUAD(x0 + 0xD7, y0 + 0x19, 0x80);
    QUAD(x1 + 0xFB, y1 + 0x19, 0x80);

    ((F4T *)p)->len = 6;
    ((F4T *)p)->mode = 0xE1000200;
    ((F4T *)p)->code = 0x2A;
    ((F4T *)p)->r = 0;
    ((F4T *)p)->g = 0xFF;
    ((F4T *)p)->b = 0xFF;
    ((F4T *)p)->x0 = 0xC8;
    ((F4T *)p)->y0 = 0xA;
    ((F4T *)p)->x1 = 0xE8;
    ((F4T *)p)->y1 = 0xA;
    ((F4T *)p)->x2 = 0xC8;
    ((F4T *)p)->y2 = 0x2A;
    ((F4T *)p)->x3 = 0xE8;
    ((F4T *)p)->y3 = 0x2A;
    addp(ot, p);
    p = (F4 *)((F4T *)p + 1);
    ((F4T *)p)->len = 6;
    ((F4T *)p)->mode = 0xE1000200;
    ((F4T *)p)->code = 0x2A;
    ((F4T *)p)->r = 0;
    ((F4T *)p)->g = g;
    ((F4T *)p)->b = b;
    ((F4T *)p)->x0 = 0xEC;
    ((F4T *)p)->y0 = 0xA;
    ((F4T *)p)->x1 = 0x10C;
    ((F4T *)p)->y1 = 0xA;
    ((F4T *)p)->x2 = 0xEC;
    ((F4T *)p)->y2 = 0x2A;
    ((F4T *)p)->x3 = 0x10C;
    ((F4T *)p)->y3 = 0x2A;
    addp(ot, p);
    p = (F4 *)((F4T *)p + 1);
    D_800EC414 = p;
}
