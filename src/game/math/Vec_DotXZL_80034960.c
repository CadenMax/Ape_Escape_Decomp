#include "ctx.h"

extern void VectorNormal(VECTOR *, VECTOR *);

s16 Vec_DotXZL_80034960(VECTOR *a, VECTOR *b) {
    VECTOR na;
    VECTOR nb;

    VectorNormal(a, &na);
    VectorNormal(b, &nb);
    return ((na.vx * nb.vx) + (na.vz * nb.vz)) / 4096;
}
