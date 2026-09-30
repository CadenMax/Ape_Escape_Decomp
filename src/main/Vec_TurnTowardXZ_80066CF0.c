#include "ctx.h"

extern s32 func_8002FC40(s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);

void Vec_TurnTowardXZ_80066CF0(SVECTOR *target, SVECTOR *dir, s32 step) {
    s32 dot;
    s32 cross;

    dot = ((target->vx * dir->vx) + (target->vz * dir->vz)) >> 12;
    if (dot < func_8002FC40(step)) {
        Matrix_Identity_8004639C((MATRIX *)0x1F800028);
        cross = ((target->vx * dir->vz) - (target->vz * dir->vx)) / 4096;
        if (cross > 0) {
            func_800308B0(step, (MATRIX *)0x1F800028);
        } else {
            func_800308B0(-step, (MATRIX *)0x1F800028);
        }
        func_800300D0((MATRIX *)0x1F800028, dir, dir);
    } else {
        *dir = *target;
    }
}
