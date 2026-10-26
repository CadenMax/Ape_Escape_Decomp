#include "ctx.h"
#include "boxing.h"

typedef struct Vec {
    s32 vx, vy, vz, pad;
} Vec;

extern Vec D_801687A0_crossProduct;
extern Vec D_801687B0_crossNormal;
extern void VectorNormal(Vec *, Vec *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

Vec Boxing_CrossNormalize_8010A51C(Vec *a, Vec *b) {
    D_801687A0_crossProduct.vx = b->vy * a->vz - a->vy * b->vz;
    D_801687A0_crossProduct.vy = b->vz * a->vx - a->vz * b->vx;
    D_801687A0_crossProduct.vz = b->vx * a->vy - a->vx * b->vy;
    while (ABS(D_801687A0_crossProduct.vx) > 0x4000 || ABS(D_801687A0_crossProduct.vy) > 0x4000 || ABS(D_801687A0_crossProduct.vz) > 0x4000) {
        D_801687A0_crossProduct.vx >>= 1;
        D_801687A0_crossProduct.vy >>= 1;
        D_801687A0_crossProduct.vz >>= 1;
    }

    if (D_801687A0_crossProduct.vx | D_801687A0_crossProduct.vy | D_801687A0_crossProduct.vz) {
        VectorNormal(&D_801687A0_crossProduct, &D_801687B0_crossNormal);
    } else {
        D_801687B0_crossNormal = D_801687A0_crossProduct;
    }

    return D_801687B0_crossNormal;
}
