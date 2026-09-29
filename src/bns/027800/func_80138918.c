#include "ctx.h"

extern s32 func_80030200(SVECTOR *a, SVECTOR *b);
extern s32 func_800303E0(s32 arg0);
extern s32 func_8002FB70(s32 arg0);
extern s32 func_8002FC40(s32 arg0);

/* Returns (x, y) moved away from the point (0xC0, 0x80), packed as a DVECTOR.
 * Nothing in this module calls it. */
s32 func_80138918(s32 arg0, s32 arg1) {
    SVECTOR sp10;
    DVECTOR out;
    s32 ang;

    sp10.vx = 0xC0 - arg0;
    sp10.vy = 0x80 - arg1;
    sp10.vz = 0;
    ang = func_800303E0(func_80030200(&sp10, &sp10)) << 5;
    out.vx = arg0 + (func_8002FB70(ang) >> 16);
    out.vy = arg1 + (func_8002FC40(ang) >> 16);
    return *(s32 *)&out;
}
