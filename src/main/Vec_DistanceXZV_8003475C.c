#include "ctx.h"

extern void func_800A3820(void *dst, int c, int n);
extern void func_800144B8(VECTOR *a, VECTOR *b);
extern void func_800303E0(int v);

void Vec_DistanceXZV_8003475C(VECTOR *a, VECTOR *b) {
    VECTOR sp10;
    VECTOR sp20;

    func_800A3820(&sp20, 0, 0x10);
    sp20.vx = a->vx - b->vx;
    sp20.vz = a->vz - b->vz;
    sp10 = sp20;
    func_800144B8(&sp10, &sp10);
    func_800303E0(sp10.vx + sp10.vz);
}
