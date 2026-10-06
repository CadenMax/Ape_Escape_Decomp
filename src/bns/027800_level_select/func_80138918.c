#include "ctx.h"

extern s32 VectorNormalSS(SVECTOR *a, SVECTOR *b);
extern s32 SquareRoot0(s32 arg0);
extern s32 rsin(s32 arg0);
extern s32 rcos(s32 arg0);

// Returns (x, y) moved away from the point (0xC0, 0x80), packed as a DVECTOR.
// Nothing in this module calls it.
s32 func_80138918(s32 x, s32 y) {
    SVECTOR d;
    DVECTOR out;
    s32 ang;

    d.vx = 0xC0 - x;
    d.vy = 0x80 - y;
    d.vz = 0;
    ang = SquareRoot0(VectorNormalSS(&d, &d)) << 5;
    out.vx = x + (rsin(ang) >> 16);
    out.vy = y + (rcos(ang) >> 16);
    return *(s32 *)&out;
}
