#include "ctx.h"

extern s32 func_8002FC40(s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);

void Vec_TurnTowardXZ_80066CF0(SVECTOR *arg0, SVECTOR *arg1, s32 arg2) {
    s32 dot;
    s32 cross;

    dot = ((arg0->vx * arg1->vx) + (arg0->vz * arg1->vz)) >> 12;
    if (dot < func_8002FC40(arg2)) {
        Matrix_Identity_8004639C((MATRIX *)0x1F800028);
        cross = ((arg0->vx * arg1->vz) - (arg0->vz * arg1->vx)) / 4096;
        if (cross > 0) {
            func_800308B0(arg2, (MATRIX *)0x1F800028);
        } else {
            func_800308B0(-arg2, (MATRIX *)0x1F800028);
        }
        func_800300D0((MATRIX *)0x1F800028, arg1, arg1);
    } else {
        *arg1 = *arg0;
    }
}
