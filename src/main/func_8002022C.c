#include "ctx.h"
#include "tag24.h"

/* H (projection distance, control reg 26) read into a general register */
#define gte_ReadH( r0 ) __asm__ volatile ( \
        "cfc2   %0, $26"                   \
        : "=r"( r0 ) )

typedef struct {
    u32 tag;
    u32 tpage;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u32 rgb1;
    s16 x1, y1;
    u32 rgb2;
    s16 x2, y2;
    u32 rgb3;
    s16 x3, y3;
} PolyG4T;

typedef struct {
    u32 flags;
    PolyG4T *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    struct {
        u32 ot[0x1000];
        u8 pad[0x78];
    } buf[2];
} Gfx;

extern Gfx D_800EC410;
extern PolyG4T *D_800EC414;
extern s32 func_80030200(SVECTOR *, SVECTOR *);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void func_8002022C(SVECTOR *a, SVECTOR *b, s32 w, u32 color) {
    SVECTOR d;
    PolyG4T *p;
    u32 *ot;
    s32 za, zb;
    s32 z;
    s32 h;
    s32 px, py;
    s32 ax, ay;
    s32 bx, by;
    s32 ax14, ay14, bx12, by12;

    p = D_800EC410.prim;
    ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
    d.vx = b->vx - a->vx;
    d.vy = b->vy - a->vy;
    d.vz = 0;
    func_80030200(&d, &d);
    za = a->vz;
    zb = b->vz;
    if (zb < za) {
        z = zb >> 2;
    } else {
        z = za >> 2;
    }
    if (z >= 0x15) {
        z -= 0x14;
    }
    if ((u32)(z - 1) >= 0x800) {
        return;
    }
    ot += z;
    gte_ReadH(h);
    if (za < 0xA4) {
        za = 0xA4;
    }
    if (zb < 0xA4) {
        zb = 0xA4;
    }
    px = w * d.vx * h;
    ax = px * 3 / za;
    py = w * d.vy * h;
    ay = py * 3 / za;
    by = py / zb;
    bx = px / zb;

    p->rgb1 = 0;
    p->rgb3 = 0;
    *(u32 *)&p->r0 = color;
    p->rgb2 = color;
    ((u8 *)p)[3] = 9;
    p->tpage = 0xE1000220;
    p->code = 0x3A;
    *(u32 *)&p->x0 = *(u32 *)a;
    *(u32 *)&p->x2 = *(u32 *)b;
    ay14 = ay >> 14;
    p->x1 = a->vx - ay14;
    ax14 = ax >> 14;
    p->y1 = a->vy + ax14;
    by12 = by >> 12;
    p->x3 = b->vx - by12;
    bx12 = bx >> 12;
    p->y3 = b->vy + bx12;
    addp(ot, p);
    p++;

    p->rgb1 = 0;
    p->rgb3 = 0;
    *(u32 *)&p->r0 = color;
    p->rgb2 = color;
    ((u8 *)p)[3] = 9;
    p->tpage = 0xE1000220;
    p->code = 0x3A;
    *(u32 *)&p->x0 = *(u32 *)a;
    *(u32 *)&p->x2 = *(u32 *)b;
    p->x1 = a->vx + ay14;
    p->y1 = a->vy - ax14;
    p->x3 = b->vx + by12;
    p->y3 = b->vy - bx12;
    addp(ot, p);
    p++;

    p->rgb1 = 0;
    p->rgb3 = 0;
    *(u32 *)&p->r0 = 0;
    p->rgb2 = color;
    ((u8 *)p)[3] = 9;
    p->tpage = 0xE1000220;
    p->code = 0x3A;
    *(u32 *)&p->x2 = *(u32 *)a;
    ax >>= 15;
    p->x0 = a->vx - ax;
    ay >>= 15;
    p->y0 = a->vy - ay;
    p->x1 = p->x0 - ay;
    p->y1 = p->y0 + ax;
    p->x3 = a->vx - ay14;
    p->y3 = a->vy + ax14;
    addp(ot, p);
    p++;

    p->rgb1 = 0;
    p->rgb3 = 0;
    *(u32 *)&p->r0 = 0;
    p->rgb2 = color;
    ((u8 *)p)[3] = 9;
    p->tpage = 0xE1000220;
    p->code = 0x3A;
    *(u32 *)&p->x2 = *(u32 *)a;
    p->x0 = a->vx - ax;
    p->y0 = a->vy - ay;
    p->x1 = p->x0 + ay;
    p->y1 = p->y0 - ax;
    p->x3 = a->vx + ay14;
    p->y3 = a->vy - ax14;
    addp(ot, p);
    p++;

    p->rgb1 = color;
    p->rgb3 = 0;
    *(u32 *)&p->r0 = 0;
    p->rgb2 = 0;
    ((u8 *)p)[3] = 9;
    p->tpage = 0xE1000220;
    p->code = 0x3A;
    *(u32 *)&p->x1 = *(u32 *)b;
    p->x0 = b->vx + by12;
    p->y0 = b->vy - bx12;
    bx >>= 13;
    p->x3 = b->vx + bx;
    by >>= 13;
    p->y3 = b->vy + by;
    p->x2 = p->x3 + by;
    p->y2 = p->y3 - bx;
    addp(ot, p);
    p++;

    p->rgb1 = color;
    p->rgb3 = 0;
    *(u32 *)&p->r0 = 0;
    p->rgb2 = 0;
    ((u8 *)p)[3] = 9;
    p->tpage = 0xE1000220;
    p->code = 0x3A;
    *(u32 *)&p->x1 = *(u32 *)b;
    p->x0 = b->vx - by12;
    p->y0 = b->vy + bx12;
    p->x3 = b->vx + bx;
    p->y3 = b->vy + by;
    p->x2 = p->x3 - by;
    p->y2 = p->y3 + bx;
    addp(ot, p);
    p++;
    D_800EC414 = p;
}
