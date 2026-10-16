#include "ctx.h"

extern void VectorNormal(VECTOR *, VECTOR *);
extern s32 ratan2(s32, s32);

s32 Vec_AngleXZ_800344E8(VECTOR *a, VECTOR *b) {
    VECTOR na;
    VECTOR nb;
    s32 dot;
    s32 cross;

    VectorNormal(a, &na);
    VectorNormal(b, &nb);
    dot = ((na.vx * nb.vx) + (na.vz * nb.vz)) >> 12;
    cross = ((na.vx * nb.vz) - (na.vz * nb.vx)) / 4096;
    return ratan2(cross, dot);
}
