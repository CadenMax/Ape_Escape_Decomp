#include "ctx.h"

typedef struct {
    s32 vx, vy, vz, pad;
} Vec;

typedef struct {
    s32 vx, vy, vz;
} Vec3;

extern Vec D_80173DA0;
extern Vec D_80173DB0;
extern void func_80128318(Vec *, Vec *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

Vec Ski_CrossNormal_8011D954(s32 ax, s32 ay, s32 az, s32 bx, s32 by, s32 bz) {
    D_80173DA0.vx = by * az - ay * bz;
    D_80173DA0.vy = bz * ax - az * bx;
    D_80173DA0.vz = bx * ay - ax * by;
    while (ABS(D_80173DA0.vx) > 0x4000 || ABS(D_80173DA0.vy) > 0x4000 || ABS(D_80173DA0.vz) > 0x4000) {
        D_80173DA0.vx >>= 1;
        D_80173DA0.vy >>= 1;
        D_80173DA0.vz >>= 1;
    }
    if (D_80173DA0.vx | D_80173DA0.vy | D_80173DA0.vz) {
        func_80128318(&D_80173DA0, &D_80173DB0);
    } else {
        D_80173DB0 = D_80173DA0;
    }
    return D_80173DB0;
}
