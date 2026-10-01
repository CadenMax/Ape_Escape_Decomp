#include "ctx.h"

extern void func_800A3820(void *, s32, s32);
extern void func_800144B8(VECTOR *a, VECTOR *b);
extern s32 func_800303E0(s32);

// Straight-line distance between two VECTORs (Monkeys_SelectNearest uses it for
// monkey-to-Spike distance).
s32 Vec_Distance_800346A4(VECTOR *a, VECTOR *b) {
    VECTOR sq;
    VECTOR d;

    func_800A3820(&d, 0, 0x10);
    d.vx = a->vx - b->vx;
    d.vy = a->vy - b->vy;
    d.vz = a->vz - b->vz;
    sq = d;
    func_800144B8(&sq, &sq);
    return func_800303E0(sq.vx + sq.vy + sq.vz);
}
