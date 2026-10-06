#include "ctx.h"

extern s32 rcos(s32);
extern s32 rsin(s32);
extern void MulMatrix(MATRIX *, MATRIX *);

void Matrix_RotateY_80014770(s32 angle, MATRIX *out) {
    MATRIX mtx;

    mtx.m[0][0] = rcos(angle);
    mtx.m[0][1] = 0;
    mtx.m[0][2] = -rsin(angle);
    mtx.m[1][0] = 0;
    mtx.m[1][1] = 0x1000;
    mtx.m[1][2] = 0;
    mtx.m[2][0] = rsin(angle);
    mtx.m[2][1] = 0;
    mtx.m[2][2] = rcos(angle);
    MulMatrix(out, &mtx);
}
