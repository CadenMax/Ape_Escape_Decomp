#include "ctx.h"

extern s32 func_80030200(SVECTOR *a, SVECTOR *b);
extern s32 func_800303E0(s32 arg0);
extern s32 func_8002FB70(s32 arg0);
extern s32 func_8002FC40(s32 arg0);

// Returns (x, y) moved away from the point (0xC0, 0x80), packed as a DVECTOR.
// Nothing in this module calls it.
s32 func_80138918(s32 x, s32 y) {
    SVECTOR d;
    DVECTOR out;
    s32 ang;

    d.vx = 0xC0 - x;
    d.vy = 0x80 - y;
    d.vz = 0;
    ang = func_800303E0(func_80030200(&d, &d)) << 5;
    out.vx = x + (func_8002FB70(ang) >> 16);
    out.vy = y + (func_8002FC40(ang) >> 16);
    return *(s32 *)&out;
}
