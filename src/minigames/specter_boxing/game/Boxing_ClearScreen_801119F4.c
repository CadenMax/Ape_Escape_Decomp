#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect4;

typedef struct {
    u32 tag;
    u8 r, g, b, code;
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

extern void func_801209D8(s32);
extern void func_8011964C(s32);
extern void func_80119868(Rect4 *, s32, s32, s32);
extern void func_801196E4(s32);

void Boxing_ClearScreen_801119F4(void) {
    Rect4 r;

    func_801209D8(0);
    func_8011964C(0);
    r.x = 0;
    r.y = 0;
    r.w = 0x140;
    r.h = 0x200;
    func_80119868(&r, 0, 0, 0);
    r.x = 0;
    r.y = 0x1FF;
    r.w = 0x140;
    r.h = 1;
    func_80119868(&r, 0, 0, 0);
    func_801196E4(0);
    func_801209D8(0);
}

void func_80111A88(p, x, y, w, h, u, v, flags)
PolyFT4 *p;
s16 x, y;
u16 w, h, u, v;
s16 flags;
{
    if (!(flags & 1)) {
        p->x2 = x;
        p->x0 = x;
        p->x3 = x + w;
        p->x1 = x + w;
    } else {
        p->x2 = x + w;
        p->x0 = x + w;
        p->x3 = x;
        p->x1 = x;
    }
    if (!(flags & 2)) {
        p->y1 = y;
        p->y0 = y;
        p->y3 = y + h;
        p->y2 = y + h;
    } else {
        p->y1 = y + h;
        p->y0 = y + h;
        p->y3 = y;
        p->y2 = y;
    }
    p->u3 = u + w;
    p->u1 = u + w;
    p->u2 = u;
    p->u0 = u;
    p->v1 = v;
    p->v0 = v;
    p->v3 = v + h;
    p->v2 = v + h;
}
