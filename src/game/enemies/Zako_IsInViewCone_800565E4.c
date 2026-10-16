#include "ctx.h"
#include "zako.h"

extern void VectorNormalSS(s16 *, s16 *);

s32 Zako_IsInViewCone_800565E4(Zako *z, s32 fovDeg, s32 minDot, s32 dx, s32 dz) {
    s16 v[3];
    s32 dot;

    z->viewAngle = (fovDeg << 12) / 360;
    v[0] = dx;
    v[1] = 0;
    v[2] = dz;
    VectorNormalSS(v, v);
    dot = (v[0] * z->dir.vx) + (v[2] * z->dir.vz);
    return minDot < (dot / 0x1000);
}
