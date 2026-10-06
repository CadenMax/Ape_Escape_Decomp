#include "ctx.h"

extern void memset(void *, s32, s32);
extern void Square0(VECTOR *a, VECTOR *b);
extern s32 SquareRoot0(s32);

// Straight-line distance between two VECTORs (Monkeys_SelectNearest uses it for
// monkey-to-Spike distance).
s32 Vec_Distance_800346A4(VECTOR *a, VECTOR *b) {
    VECTOR sq;
    VECTOR d;

    memset(&d, 0, 0x10);
    d.vx = a->vx - b->vx;
    d.vy = a->vy - b->vy;
    d.vz = a->vz - b->vz;
    sq = d;
    Square0(&sq, &sq);
    return SquareRoot0(sq.vx + sq.vy + sq.vz);
}
