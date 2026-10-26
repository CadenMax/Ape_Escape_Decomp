#include "ctx.h"
#include "libgpu.h"

extern void VSync(s32);
extern void SetDispMask(s32);
extern void ClearImage(RECT *, s32, s32, s32);
extern void DrawSync(s32);

void Boxing_ClearScreen_801119F4(void) {
    RECT r;

    VSync(0);
    SetDispMask(0);
    r.x = 0;
    r.y = 0;
    r.w = 0x140;
    r.h = 0x200;
    ClearImage(&r, 0, 0, 0);
    r.x = 0;
    r.y = 0x1FF;
    r.w = 0x140;
    r.h = 1;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    VSync(0);
}

void Boxing_SetPolyFT4Rect_80111A88(p, x, y, w, h, u, v, flags)
POLY_FT4 *p;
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
