#include "ctx.h"

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_80031490(MATRIX *, MATRIX *);

void Matrix_RotateY_80014770(s32 arg0, MATRIX *arg1) {
    MATRIX mtx;

    mtx.m[0][0] = func_8002FC40(arg0);
    mtx.m[0][1] = 0;
    mtx.m[0][2] = -func_8002FB70(arg0);
    mtx.m[1][0] = 0;
    mtx.m[1][1] = 0x1000;
    mtx.m[1][2] = 0;
    mtx.m[2][0] = func_8002FB70(arg0);
    mtx.m[2][1] = 0;
    mtx.m[2][2] = func_8002FC40(arg0);
    func_80031490(arg1, &mtx);
}
