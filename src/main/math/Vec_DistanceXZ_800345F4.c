#include "ctx.h"

extern void func_800A3820(void *, int, int);
extern void func_800144B8(VECTOR *a, VECTOR *b);
extern void func_800303E0(int);

// Horizontal (XZ-plane) distance from a VECTOR to an SVECTOR; declared void in
// this matched source but the result is left in v0 and used by callers (e.g.
// Monkey_SelectLOD with the camera eye).
void Vec_DistanceXZ_800345F4(VECTOR *a, SVECTOR *b) {
    VECTOR sq;
    VECTOR d;

    func_800A3820(&d, 0, 0x10);
    d.vx = a->vx - b->vx;
    d.vy = a->vy - b->vy;
    d.vz = a->vz - b->vz;
    sq = d;
    func_800144B8(&sq, &sq);
    func_800303E0(sq.vx + sq.vz);
}
