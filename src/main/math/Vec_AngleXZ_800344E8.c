#include "ctx.h"

extern void func_800301D0(VECTOR *, VECTOR *);
extern s32 func_800145F0(s32, s32);

s32 Vec_AngleXZ_800344E8(VECTOR *a, VECTOR *b) {
    VECTOR na;
    VECTOR nb;
    s32 dot;
    s32 cross;

    func_800301D0(a, &na);
    func_800301D0(b, &nb);
    dot = ((na.vx * nb.vx) + (na.vz * nb.vz)) >> 12;
    cross = ((na.vx * nb.vz) - (na.vz * nb.vx)) / 4096;
    return func_800145F0(cross, dot);
}
