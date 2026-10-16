#include "ctx.h"

extern s32 VectorNormalSS(SVECTOR *a, SVECTOR *b);
extern s32 SquareRoot0(s32 arg0);
extern s32 rsin(s32 arg0);
extern s32 rcos(s32 arg0);

// Returns (x + (rsin(a) >> 16), y + (rcos(a) >> 16)) packed as a DVECTOR, a = 32 x the distance
// from (x, y) to (0xC0, 0x80). rsin/rcos stay within +-4096, so each offset is 0 or -1. Nothing in this module calls it.
s32 Unused_SinCosNudge_80138918(s32 x, s32 y) {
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
