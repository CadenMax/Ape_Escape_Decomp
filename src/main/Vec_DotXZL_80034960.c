#include "ctx.h"

extern void func_800301D0(VECTOR *, VECTOR *);

s16 Vec_DotXZL_80034960(VECTOR *a, VECTOR *b) {
    VECTOR na;
    VECTOR nb;

    func_800301D0(a, &na);
    func_800301D0(b, &nb);
    return ((na.vx * nb.vx) + (na.vz * nb.vz)) / 4096;
}
