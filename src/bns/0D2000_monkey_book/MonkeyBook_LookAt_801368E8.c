#include "ctx.h"

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern void func_800301D0(VECTOR *, VECTOR *);
extern int func_800303E0(int);
extern void func_80030470(MATRIX *, VECTOR *, VECTOR *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);

void MonkeyBook_LookAt_801368E8(SVECTOR *a, SVECTOR *b)
{
    VECTOR d;
    VECTOR n;
    int cy;
    int sy;
    int ny;
    int r;

    D_800E7980_viewMatrix.t[0] = -a->vx;
    D_800E7980_viewMatrix.t[1] = -a->vy;
    D_800E7980_viewMatrix.t[2] = -a->vz;

    d.vx = b->vx - a->vx;
    d.vy = 0;
    d.vz = b->vz - a->vz;
    if (d.vx == 0 && d.vz == 0) {
        d.vz = 0x1000;
    }
    func_800301D0(&d, &n);
    cy = n.vz;
    sy = -n.vx;
    d.vy = b->vy - a->vy;
    func_800301D0(&d, &n);
    ny = n.vy;
    r = func_800303E0(n.vz * n.vz + n.vx * n.vx);
    D_800E7980_viewMatrix.m[0][0] = cy;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = sy;
    D_800E7980_viewMatrix.m[1][0] = (sy * ny) >> 12;
    D_800E7980_viewMatrix.m[1][1] = r;
    D_800E7980_viewMatrix.m[1][2] = (-(ny * cy)) >> 12;
    D_800E7980_viewMatrix.m[2][0] = (-(r * sy)) >> 12;
    D_800E7980_viewMatrix.m[2][1] = ny;
    D_800E7980_viewMatrix.m[2][2] = (r * cy) >> 12;
    func_80030470(&D_800E7980_viewMatrix, (VECTOR *)D_800E7980_viewMatrix.t, (VECTOR *)D_800E7980_viewMatrix.t);
    func_8002FF70(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
