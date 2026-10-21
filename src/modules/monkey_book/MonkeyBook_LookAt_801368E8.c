#include "ctx.h"

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern void VectorNormal(VECTOR *, VECTOR *);
extern int SquareRoot0(int);
extern void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);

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

    VectorNormal(&d, &n);
    cy = n.vz;
    sy = -n.vx;
    d.vy = b->vy - a->vy;
    VectorNormal(&d, &n);
    ny = n.vy;
    r = SquareRoot0(n.vz * n.vz + n.vx * n.vx);
    D_800E7980_viewMatrix.m[0][0] = cy;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = sy;
    D_800E7980_viewMatrix.m[1][0] = (sy * ny) >> 12;
    D_800E7980_viewMatrix.m[1][1] = r;
    D_800E7980_viewMatrix.m[1][2] = (-(ny * cy)) >> 12;
    D_800E7980_viewMatrix.m[2][0] = (-(r * sy)) >> 12;
    D_800E7980_viewMatrix.m[2][1] = ny;
    D_800E7980_viewMatrix.m[2][2] = (r * cy) >> 12;
    ApplyMatrixLV(&D_800E7980_viewMatrix, (VECTOR *)D_800E7980_viewMatrix.t, (VECTOR *)D_800E7980_viewMatrix.t);
    CompMatrix(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
