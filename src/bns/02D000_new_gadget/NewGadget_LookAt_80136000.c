#include "ctx.h"

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern void func_800301D0(VECTOR *, VECTOR *);
extern s32 func_800303E0(s32);
extern void func_80030470(MATRIX *, VECTOR *, VECTOR *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800305D0(MATRIX *, VECTOR *);

void NewGadget_LookAt_80136000(SVECTOR *eye, SVECTOR *target) {
    VECTOR dir;
    VECTOR unit;
    MATRIX scaleMtx;
    VECTOR scale;
    s32 x0;
    s32 z0;
    s32 y1;
    s32 n;

    D_800E7980_viewMatrix.t[0] = -eye->vx;
    D_800E7980_viewMatrix.t[1] = -eye->vy;
    D_800E7980_viewMatrix.t[2] = -eye->vz;
    dir.vx = target->vx - eye->vx;
    dir.vy = 0;
    dir.vz = target->vz - eye->vz;
    if (dir.vx == 0 && dir.vz == 0) {
        dir.vz = 0x1000;
    }
    func_800301D0(&dir, &unit);
    x0 = -unit.vx;
    z0 = unit.vz;
    dir.vy = target->vy - eye->vy;
    func_800301D0(&dir, &unit);
    y1 = unit.vy;
    n = func_800303E0(unit.vz * unit.vz + unit.vx * unit.vx);
    D_800E7980_viewMatrix.m[0][0] = z0;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = x0;
    D_800E7980_viewMatrix.m[1][0] = (x0 * y1) >> 12;
    D_800E7980_viewMatrix.m[1][1] = n;
    D_800E7980_viewMatrix.m[1][2] = (-(y1 * z0)) >> 12;
    D_800E7980_viewMatrix.m[2][0] = (-(n * x0)) >> 12;
    D_800E7980_viewMatrix.m[2][1] = y1;
    D_800E7980_viewMatrix.m[2][2] = (n * z0) >> 12;
    func_80030470(&D_800E7980_viewMatrix, (VECTOR *)D_800E7980_viewMatrix.t, (VECTOR *)D_800E7980_viewMatrix.t);
    func_8002FF70(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
    Matrix_Identity_8004639C(&scaleMtx);
    scale.vx = 0x2000;
    scale.vy = 0x2000;
    scale.vz = 0x2000;
    func_800305D0(&scaleMtx, &scale);
    func_8002FF70(&scaleMtx, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
