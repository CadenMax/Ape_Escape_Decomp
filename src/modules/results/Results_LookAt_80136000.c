#include "ctx.h"

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern void VectorNormal(VECTOR *, VECTOR *);
extern s32 SquareRoot0(s32);
extern void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void ScaleMatrixL(MATRIX *, VECTOR *);

void Results_LookAt_80136000(SVECTOR *eye, SVECTOR *target) {
    VECTOR dir;
    VECTOR unit;
    MATRIX scaleMtx;
    VECTOR scale;
    s32 nx, nz, ny;
    s32 r;

    D_800E7980_viewMatrix.t[0] = -eye->vx;
    D_800E7980_viewMatrix.t[1] = -eye->vy;
    D_800E7980_viewMatrix.t[2] = -eye->vz;

    dir.vx = target->vx - eye->vx;
    dir.vy = 0;
    dir.vz = target->vz - eye->vz;
    if (dir.vx == 0 && dir.vz == 0) {
        dir.vz = 0x1000;
    }

    VectorNormal(&dir, &unit);
    nx = -unit.vx;
    nz = unit.vz;
    dir.vy = target->vy - eye->vy;
    VectorNormal(&dir, &unit);
    ny = unit.vy;
    r = SquareRoot0(unit.vz * unit.vz + unit.vx * unit.vx);

    D_800E7980_viewMatrix.m[0][0] = nz;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = nx;
    D_800E7980_viewMatrix.m[1][0] = (nx * ny) >> 12;
    D_800E7980_viewMatrix.m[1][1] = r;
    D_800E7980_viewMatrix.m[1][2] = (-(ny * nz)) >> 12;
    D_800E7980_viewMatrix.m[2][0] = (-(r * nx)) >> 12;
    D_800E7980_viewMatrix.m[2][1] = ny;
    D_800E7980_viewMatrix.m[2][2] = (r * nz) >> 12;

    ApplyMatrixLV(&D_800E7980_viewMatrix, (VECTOR *)&D_800E7980_viewMatrix.t[0], (VECTOR *)&D_800E7980_viewMatrix.t[0]);
    CompMatrix(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);

    Matrix_Identity_8004639C(&scaleMtx);
    scale.vx = 0x2000;
    scale.vy = 0x2000;
    scale.vz = 0x2000;
    ScaleMatrixL(&scaleMtx, &scale);
    CompMatrix(&scaleMtx, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
