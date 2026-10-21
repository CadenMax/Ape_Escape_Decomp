#include "ctx.h"

typedef struct {
    s32 vx, vy, vz, pad;
} Vec;

typedef struct {
    s32 vx, vy, vz;
} Vec3;

extern Vec D_80173DA0_crossVec;
extern Vec D_80173DB0_crossNormal;
extern void VectorNormal(Vec *, Vec *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

Vec Ski_CrossNormal_8011D954(s32 ax, s32 ay, s32 az, s32 bx, s32 by, s32 bz) {
    D_80173DA0_crossVec.vx = by * az - ay * bz;
    D_80173DA0_crossVec.vy = bz * ax - az * bx;
    D_80173DA0_crossVec.vz = bx * ay - ax * by;
    while (ABS(D_80173DA0_crossVec.vx) > 0x4000 || ABS(D_80173DA0_crossVec.vy) > 0x4000 || ABS(D_80173DA0_crossVec.vz) > 0x4000) {
        D_80173DA0_crossVec.vx >>= 1;
        D_80173DA0_crossVec.vy >>= 1;
        D_80173DA0_crossVec.vz >>= 1;
    }

    if (D_80173DA0_crossVec.vx | D_80173DA0_crossVec.vy | D_80173DA0_crossVec.vz) {
        VectorNormal(&D_80173DA0_crossVec, &D_80173DB0_crossNormal);
    } else {
        D_80173DB0_crossNormal = D_80173DA0_crossVec;
    }

    return D_80173DB0_crossNormal;
}
