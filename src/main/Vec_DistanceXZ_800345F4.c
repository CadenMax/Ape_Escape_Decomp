#include "ctx.h"

extern void func_800A3820(void *, int, int);
extern void func_800144B8(VECTOR *a, VECTOR *b);
extern void func_800303E0(int);

/* Horizontal (XZ-plane) distance from a VECTOR to an SVECTOR; declared void in
 * this matched source but the result is left in v0 and used by callers (e.g.
 * Monkey_SelectLOD with the camera eye). */
void Vec_DistanceXZ_800345F4(VECTOR *a, SVECTOR *b) {
    VECTOR sp10;
    VECTOR sp20;

    func_800A3820(&sp20, 0, 0x10);
    sp20.vx = a->vx - b->vx;
    sp20.vy = a->vy - b->vy;
    sp20.vz = a->vz - b->vz;
    sp10 = sp20;
    func_800144B8(&sp10, &sp10);
    func_800303E0(sp10.vx + sp10.vz);
}
