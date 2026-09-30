#include "ctx.h"

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern long func_800301D0(VECTOR *, VECTOR *);
extern long func_800303E0(long);
extern void func_80030470(MATRIX *, VECTOR *, VECTOR *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800305D0(MATRIX *, VECTOR *);

void Briefing_LookAt_80136000(SVECTOR *eye, SVECTOR *target)
{
    VECTOR dir;
    VECTOR out;
    MATRIX scaleMtx;
    VECTOR scale;
    long a, b, c, r;

    D_800E7980_viewMatrix.t[0] = -eye->vx;
    D_800E7980_viewMatrix.t[1] = -eye->vy;
    D_800E7980_viewMatrix.t[2] = -eye->vz;

    dir.vx = target->vx - eye->vx;
    dir.vy = 0;
    dir.vz = target->vz - eye->vz;
    if (dir.vx == 0 && dir.vz == 0) {
        dir.vz = 0x1000;
    }
    func_800301D0(&dir, &out);
    a = -out.vx;
    c = out.vz;
    dir.vy = target->vy - eye->vy;
    func_800301D0(&dir, &out);
    b = out.vy;
    r = func_800303E0(out.vz * out.vz + out.vx * out.vx);

    D_800E7980_viewMatrix.m[0][0] = c;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = a;
    D_800E7980_viewMatrix.m[1][0] = (a * b) >> 12;
    D_800E7980_viewMatrix.m[1][1] = r;
    D_800E7980_viewMatrix.m[1][2] = -(b * c) >> 12;
    D_800E7980_viewMatrix.m[2][0] = -(r * a) >> 12;
    D_800E7980_viewMatrix.m[2][1] = b;
    D_800E7980_viewMatrix.m[2][2] = (r * c) >> 12;

    func_80030470(&D_800E7980_viewMatrix, (VECTOR *)&D_800E7980_viewMatrix.t[0], (VECTOR *)&D_800E7980_viewMatrix.t[0]);
    func_8002FF70(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);

    Matrix_Identity_8004639C(&scaleMtx);
    scale.vx = 0x2000;
    scale.vy = 0x2000;
    scale.vz = 0x2000;
    func_800305D0(&scaleMtx, &scale);
    func_8002FF70(&scaleMtx, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
