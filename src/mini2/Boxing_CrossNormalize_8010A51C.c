#include "ctx.h"

typedef struct {
    s32 vx, vy, vz, pad;
} Vec;

extern Vec D_801687A0;
extern Vec D_801687B0;
extern void func_8011C638(Vec *, Vec *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

Vec Boxing_CrossNormalize_8010A51C(Vec *a, Vec *b) {
    D_801687A0.vx = b->vy * a->vz - a->vy * b->vz;
    D_801687A0.vy = b->vz * a->vx - a->vz * b->vx;
    D_801687A0.vz = b->vx * a->vy - a->vx * b->vy;
    while (ABS(D_801687A0.vx) > 0x4000 || ABS(D_801687A0.vy) > 0x4000 || ABS(D_801687A0.vz) > 0x4000) {
        D_801687A0.vx >>= 1;
        D_801687A0.vy >>= 1;
        D_801687A0.vz >>= 1;
    }
    if (D_801687A0.vx | D_801687A0.vy | D_801687A0.vz) {
        func_8011C638(&D_801687A0, &D_801687B0);
    } else {
        D_801687B0 = D_801687A0;
    }
    return D_801687B0;
}
