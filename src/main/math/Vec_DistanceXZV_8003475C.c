#include "ctx.h"

extern void memset(void *dst, int c, int n);
extern void Square0(VECTOR *a, VECTOR *b);
extern void SquareRoot0(int v);

void Vec_DistanceXZV_8003475C(VECTOR *a, VECTOR *b) {
    VECTOR sq;
    VECTOR d;

    memset(&d, 0, 0x10);
    d.vx = a->vx - b->vx;
    d.vz = a->vz - b->vz;
    sq = d;
    Square0(&sq, &sq);
    SquareRoot0(sq.vx + sq.vz);
}
