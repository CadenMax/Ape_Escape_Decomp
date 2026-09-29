#include "ctx.h"

extern void func_800A3820(void *, s32, s32);
extern void func_800144B8(VECTOR *a, VECTOR *b);
extern s32 func_800303E0(s32);

/* Straight-line distance between two VECTORs (Monkeys_SelectNearest uses it for
 * monkey-to-Spike distance). */
s32 Vec_Distance_800346A4(VECTOR *a, VECTOR *b) {
    VECTOR sp10;
    VECTOR sp20;

    func_800A3820(&sp20, 0, 0x10);
    sp20.vx = a->vx - b->vx;
    sp20.vy = a->vy - b->vy;
    sp20.vz = a->vz - b->vz;
    sp10 = sp20;
    func_800144B8(&sp10, &sp10);
    return func_800303E0(sp10.vx + sp10.vy + sp10.vz);
}
