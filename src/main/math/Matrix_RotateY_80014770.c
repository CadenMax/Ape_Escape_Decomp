#include "ctx.h"

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_80031490(MATRIX *, MATRIX *);

void Matrix_RotateY_80014770(s32 angle, MATRIX *out) {
    MATRIX mtx;

    mtx.m[0][0] = func_8002FC40(angle);
    mtx.m[0][1] = 0;
    mtx.m[0][2] = -func_8002FB70(angle);
    mtx.m[1][0] = 0;
    mtx.m[1][1] = 0x1000;
    mtx.m[1][2] = 0;
    mtx.m[2][0] = func_8002FB70(angle);
    mtx.m[2][1] = 0;
    mtx.m[2][2] = func_8002FC40(angle);
    func_80031490(out, &mtx);
}
