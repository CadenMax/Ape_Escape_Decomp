#include "ctx.h"

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern void VectorNormal(VECTOR *, VECTOR *);
extern s32 SquareRoot0(s32);
extern void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);

// Points the view matrix D_800E7980_viewMatrix from `a` towards `b`: yaw from the XZ
// direction, then pitch, with the translation set to -a and rotated into view
// space. Finally combined with D_800AF180_aspectMatrix (unknown).
void LevelSelect_LookAt_8013853C(SVECTOR *a, SVECTOR *b) {
    VECTOR dir;
    VECTOR nrm;
    s32 x1;
    s32 z1;
    s32 y;
    s32 len;

    D_800E7980_viewMatrix.t[0] = -a->vx;
    D_800E7980_viewMatrix.t[1] = -a->vy;
    D_800E7980_viewMatrix.t[2] = -a->vz;

    dir.vx = b->vx - a->vx;
    dir.vy = 0;
    dir.vz = b->vz - a->vz;
    if (dir.vx == 0 && dir.vz == 0) {
        dir.vz = 0x1000;
    }

    VectorNormal(&dir, &nrm);
    x1 = -nrm.vx;
    z1 = nrm.vz;
    dir.vy = b->vy - a->vy;
    VectorNormal(&dir, &nrm);
    y = nrm.vy;
    len = SquareRoot0(nrm.vz * nrm.vz + nrm.vx * nrm.vx);

    D_800E7980_viewMatrix.m[0][0] = z1;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = x1;
    D_800E7980_viewMatrix.m[1][1] = len;
    D_800E7980_viewMatrix.m[2][1] = y;
    D_800E7980_viewMatrix.m[1][0] = (x1 * y) >> 12;
    D_800E7980_viewMatrix.m[1][2] = (-(y * z1)) >> 12;
    D_800E7980_viewMatrix.m[2][0] = (-(len * x1)) >> 12;
    D_800E7980_viewMatrix.m[2][2] = (len * z1) >> 12;

    ApplyMatrixLV(&D_800E7980_viewMatrix, (VECTOR *)D_800E7980_viewMatrix.t, (VECTOR *)D_800E7980_viewMatrix.t);
    CompMatrix(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
