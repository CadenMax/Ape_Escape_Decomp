#include "ctx.h"

extern s32 rcos(s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);

void Vec_TurnTowardXZ_80066CF0(SVECTOR *target, SVECTOR *dir, s32 step) {
    s32 dot;
    s32 cross;

    dot = ((target->vx * dir->vx) + (target->vz * dir->vz)) >> 12;
    if (dot < rcos(step)) {
        Matrix_Identity_8004639C((MATRIX *)0x1F800028);
        cross = ((target->vx * dir->vz) - (target->vz * dir->vx)) / 4096;
        if (cross > 0) {
            RotMatrixY(step, (MATRIX *)0x1F800028);
        } else {
            RotMatrixY(-step, (MATRIX *)0x1F800028);
        }

        ApplyMatrixSV((MATRIX *)0x1F800028, dir, dir);
    } else {
        *dir = *target;
    }
}
