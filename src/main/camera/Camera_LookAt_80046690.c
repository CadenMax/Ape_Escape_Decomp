#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern MATRIX D_800AF180_aspectMatrix;
extern MATRIX D_800EC090;

extern void func_800301D0(VECTOR *, VECTOR *);
extern s32 func_800303E0(s32);
extern s16 func_8002FC40(s32);
extern s16 func_8002FB70(s32);
extern void func_800A3820(void *, s32, s32);
extern void func_80031850(MATRIX *, MATRIX *, MATRIX *);
extern void func_80030470(MATRIX *, VECTOR *, VECTOR *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern s32 Room_AreaAt_80079858(s32, s32, s32);

// Builds view matrix *m (translation -eye, yaw then pitch towards `at`) and a
// related matrix *m2, with `roll`. The in-game camera passes
// D_800F4670_cameraEye / D_800F4678_cameraAt and D_800E7980_viewMatrix.
void Camera_LookAt_80046690(SVECTOR *eye, SVECTOR *at, MATRIX *m, MATRIX *m2, s16 roll) {
    VECTOR d;
    VECTOR n;
    MATRIX rot;
    s32 x;
    s32 z;
    s32 y;
    s32 r;
    s16 s;
    s16 c;

    m->t[0] = -eye->vx;
    m->t[1] = -eye->vy;
    m->t[2] = -eye->vz;
    d.vx = at->vx - eye->vx;
    d.vy = 0;
    d.vz = at->vz - eye->vz;
    if (d.vx == 0 && d.vz == 0) {
        d.vz = 0x1000;
    }
    func_800301D0(&d, &n);
    x = n.vx;
    z = n.vz;
    d.vy = at->vy - eye->vy;
    func_800301D0(&d, &n);
    y = n.vy;
    r = func_800303E0(n.vz * n.vz + n.vx * n.vx);
    m->m[0][0] = z;
    m->m[0][1] = 0;
    m->m[0][2] = -x;
    m->m[1][1] = r;
    m->m[2][1] = y;
    m->m[1][0] = (-x * y) >> 12;
    m->m[1][2] = -(y * z) >> 12;
    m->m[2][0] = -(r * -x) >> 12;
    m->m[2][2] = (r * z) >> 12;
    m2->m[2][2] = z;
    m2->m[0][0] = z;
    m2->m[2][1] = 0;
    m2->m[1][2] = 0;
    m2->m[1][0] = 0;
    m2->m[0][1] = 0;
    m2->m[0][2] = x;
    m2->m[2][0] = -x;
    m2->m[1][1] = 0x1000;
    if (roll != 0) {
        s = func_8002FC40(roll);
        c = func_8002FB70(roll);
        rot.m[0][0] = s;
        rot.m[0][1] = c;
        rot.m[0][2] = 0;
        // do/while(0): keeps these stores ahead of the memset call's argument setup; needed for the byte match
        do {
            rot.m[1][0] = -c;
            rot.m[1][1] = s;
        } while (0);
        rot.m[1][2] = 0;
        rot.m[2][0] = 0;
        rot.m[2][1] = 0;
        rot.m[2][2] = 0x1000;
        func_800A3820(rot.t, 0, 12);
        func_80031850(&rot, m, m);
    }
    func_80030470(m, (VECTOR *)m->t, (VECTOR *)m->t);
    func_8002FF70(&D_800AF180_aspectMatrix, m, m);
    func_80031850(m, m2, &D_800EC090);
    D_800EC410_game.cameraArea = Room_AreaAt_80079858(eye->vx, eye->vy, eye->vz);
}
