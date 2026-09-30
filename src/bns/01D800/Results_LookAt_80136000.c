#include "ctx.h"

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180;
extern void func_800301D0(VECTOR *, VECTOR *);
extern s32 func_800303E0(s32);
extern void func_80030470(MATRIX *, VECTOR *, VECTOR *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800305D0(MATRIX *, VECTOR *);

void Results_LookAt_80136000(SVECTOR *arg0, SVECTOR *arg1) {
    VECTOR sp10;
    VECTOR sp20;
    MATRIX sp30;
    VECTOR sp50;
    s32 nx, nz, ny;
    s32 r;

    D_800E7980_viewMatrix.t[0] = -arg0->vx;
    D_800E7980_viewMatrix.t[1] = -arg0->vy;
    D_800E7980_viewMatrix.t[2] = -arg0->vz;

    sp10.vx = arg1->vx - arg0->vx;
    sp10.vy = 0;
    sp10.vz = arg1->vz - arg0->vz;
    if (sp10.vx == 0 && sp10.vz == 0) {
        sp10.vz = 0x1000;
    }
    func_800301D0(&sp10, &sp20);
    nx = -sp20.vx;
    nz = sp20.vz;
    sp10.vy = arg1->vy - arg0->vy;
    func_800301D0(&sp10, &sp20);
    ny = sp20.vy;
    r = func_800303E0(sp20.vz * sp20.vz + sp20.vx * sp20.vx);

    D_800E7980_viewMatrix.m[0][0] = nz;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = nx;
    D_800E7980_viewMatrix.m[1][0] = (nx * ny) >> 12;
    D_800E7980_viewMatrix.m[1][1] = r;
    D_800E7980_viewMatrix.m[1][2] = (-(ny * nz)) >> 12;
    D_800E7980_viewMatrix.m[2][0] = (-(r * nx)) >> 12;
    D_800E7980_viewMatrix.m[2][1] = ny;
    D_800E7980_viewMatrix.m[2][2] = (r * nz) >> 12;

    func_80030470(&D_800E7980_viewMatrix, (VECTOR *)&D_800E7980_viewMatrix.t[0], (VECTOR *)&D_800E7980_viewMatrix.t[0]);
    func_8002FF70(&D_800AF180, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);

    Matrix_Identity_8004639C(&sp30);
    sp50.vx = 0x2000;
    sp50.vy = 0x2000;
    sp50.vz = 0x2000;
    func_800305D0(&sp30, &sp50);
    func_8002FF70(&sp30, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
