#include "ctx.h"

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern void func_800301D0(VECTOR *, VECTOR *);
extern s32 func_800303E0(s32);
extern void func_80030470(MATRIX *, VECTOR *, VECTOR *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);

void MemCard_LookAt_801368E8(SVECTOR *eye, SVECTOR *target) {
    VECTOR dir;
    VECTOR nrm;
    s32 x;
    s32 z;
    s32 y;
    s32 ret;

    D_800E7980_viewMatrix.t[0] = -eye->vx;
    D_800E7980_viewMatrix.t[1] = -eye->vy;
    D_800E7980_viewMatrix.t[2] = -eye->vz;

    dir.vx = target->vx - eye->vx;
    dir.vy = 0;
    dir.vz = target->vz - eye->vz;
    if (dir.vx == 0 && dir.vz == 0) {
        dir.vz = 0x1000;
    }
    func_800301D0(&dir, &nrm);
    x = -nrm.vx;
    z = nrm.vz;
    dir.vy = target->vy - eye->vy;
    func_800301D0(&dir, &nrm);
    y = nrm.vy;
    ret = func_800303E0(nrm.vz * nrm.vz + nrm.vx * nrm.vx);

    D_800E7980_viewMatrix.m[0][0] = z;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = x;
    D_800E7980_viewMatrix.m[1][0] = (x * y) >> 12;
    D_800E7980_viewMatrix.m[1][1] = ret;
    D_800E7980_viewMatrix.m[1][2] = -(y * z) >> 12;
    D_800E7980_viewMatrix.m[2][0] = -(ret * x) >> 12;
    D_800E7980_viewMatrix.m[2][1] = y;
    D_800E7980_viewMatrix.m[2][2] = (ret * z) >> 12;

    func_80030470(&D_800E7980_viewMatrix, (VECTOR *)&D_800E7980_viewMatrix.t[0], (VECTOR *)&D_800E7980_viewMatrix.t[0]);
    func_8002FF70(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
