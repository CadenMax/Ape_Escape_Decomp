#include "ctx.h"

extern void func_800A3820(void *dst, int c, int n);
extern void func_800144B8(VECTOR *a, VECTOR *b);
extern void func_800303E0(int v);

void Vec_DistanceXZV_8003475C(VECTOR *a, VECTOR *b) {
    VECTOR sq;
    VECTOR d;

    func_800A3820(&d, 0, 0x10);
    d.vx = a->vx - b->vx;
    d.vz = a->vz - b->vz;
    sq = d;
    func_800144B8(&sq, &sq);
    func_800303E0(sq.vx + sq.vz);
}
