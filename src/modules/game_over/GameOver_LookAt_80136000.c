#include "ctx.h"

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;

extern void VectorNormal(VECTOR *, VECTOR *);
extern s32 SquareRoot0(s32);
extern void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void ScaleMatrixL(MATRIX *, VECTOR *);

void GameOver_LookAt_80136000(SVECTOR *a, SVECTOR *b) {
    VECTOR d;
    VECTOR out;
    MATRIX m;
    VECTOR scale;
    s32 x1;
    s32 z1;
    s32 y2;
    s32 r;

    D_800E7980_viewMatrix.t[0] = -a->vx;
    D_800E7980_viewMatrix.t[1] = -a->vy;
    D_800E7980_viewMatrix.t[2] = -a->vz;

    d.vx = b->vx - a->vx;
    d.vy = 0;
    d.vz = b->vz - a->vz;
    if (d.vx == 0 && d.vz == 0) {
        d.vz = 0x1000;
    }

    VectorNormal(&d, &out);
    x1 = -out.vx;
    z1 = out.vz;
    d.vy = b->vy - a->vy;
    VectorNormal(&d, &out);
    y2 = out.vy;
    r = SquareRoot0(out.vz * out.vz + out.vx * out.vx);

    D_800E7980_viewMatrix.m[0][0] = z1;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = x1;
    D_800E7980_viewMatrix.m[1][0] = (x1 * y2) >> 12;
    D_800E7980_viewMatrix.m[1][1] = r;
    D_800E7980_viewMatrix.m[1][2] = (-(y2 * z1)) >> 12;
    D_800E7980_viewMatrix.m[2][0] = (-(r * x1)) >> 12;
    D_800E7980_viewMatrix.m[2][1] = y2;
    D_800E7980_viewMatrix.m[2][2] = (r * z1) >> 12;

    ApplyMatrixLV(&D_800E7980_viewMatrix, (VECTOR *)&D_800E7980_viewMatrix.t[0], (VECTOR *)&D_800E7980_viewMatrix.t[0]);
    CompMatrix(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);

    Matrix_Identity_8004639C(&m);
    scale.vx = 0x2000;
    scale.vy = 0x2000;
    scale.vz = 0x2000;
    ScaleMatrixL(&m, &scale);
    CompMatrix(&m, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
