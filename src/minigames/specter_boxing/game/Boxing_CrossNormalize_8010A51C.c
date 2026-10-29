// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_VectorNormal
#include "ctx.h"
#include "boxing.h"

typedef struct Vec {
    s32 vx, vy, vz, pad;
} Vec;

// Declared as returning void and taking v0 as Vec * and v1 as Vec * (Sony's declaration in libgte.h: s32
// VectorNormal(VECTOR *v0, VECTOR *v1)): the shipped code in this file needs it.
extern void VectorNormal(Vec *, Vec *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern Vec D_801687A0_crossProduct;
extern Vec D_801687B0_crossNormal;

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
