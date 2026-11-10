// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80135D40_camRot
#include "ctx.h"
#include "boxer.h"
#include "libgte.h"
#include "boxing.h"

// Declared as `SVECTOR D_80135D40_camRot` (boxing.h declares `s16 D_80135D40_camRot`): the shipped code in this file
// needs it.
// D_80135D42_camRotY and D_80135D44_camRotZ are its vy and vz.
SVECTOR D_80135D40_camRot = { 0 };

void Boxing_CameraFight_8010BE34(void) {
    Boxer *e;
    MATRIX *m;
    MATRIX *m2;
    MATRIX *m0;
    SVECTOR v;
    SVECTOR a;
    SVECTOR r;
    u16 f;
    s16 i;
    s16 k;
    s16 cnt;
    s16 dz;
    s16 rx;

    f = D_80135D08_gameFlags;
    e = D_80146380_boxers;

    if (f & BOXING_GAME_DOWN_COUNT) {
        if ((f & (BOXING_GAME_BOXER0_DOWN | BOXING_GAME_BOXER1_DOWN | BOXING_GAME_VS_MODE)) == (BOXING_GAME_BOXER0_DOWN | BOXING_GAME_BOXER1_DOWN | BOXING_GAME_VS_MODE)) {
            cnt = 2;
            k = 0;
            dz = 0x1388;
            rx = 0x300;
            D_80135D08_gameFlags = f | BOXING_GAME_SPLIT_VIEW;
        } else {
            cnt = 1;
            dz = 0xED8;
            rx = 0x380;
            k = f & BOXING_GAME_BOXER0_DOWN;
            k = k == 0;
            D_80135D08_gameFlags = f & ~BOXING_GAME_SPLIT_VIEW;
        }

        for (i = 0; i < cnt; i++, k++) {
            if (i == 0) {
                m = &D_801360E0_camMatrix;
            } else {
                m = &D_80147450_camMatrix2;
            }

            e = &D_80146380_boxers[k];
            D_80135D40_camRot.vx = rx;
            D_80135D40_camRot.vy = 0;
            D_80135D40_camRot.vz = 0;
            RotMatrix(&D_80135D40_camRot, m);
            ApplyMatrixSV(m, &e->rootPos, &v);
            m->t[0] = -v.vx;
            m->t[1] = -v.vy;
            m->t[2] = dz - v.vz;
        }
    } else {
        m0 = &D_801360E0_camMatrix;
        D_80135D40_camRot.vx = 0x240;
        D_80135D40_camRot.vy = -e->facing;
        D_80135D40_camRot.vz = 0;
        m0->t[1] = 0x46;
        m0->t[0] = 0;
        m0->t[2] = 0xFA0;
        RotMatrix(&D_80135D40_camRot, m0);
        m2 = &D_80147450_camMatrix2;
        *m2 = *m0;
        a.vx = (e[0].x + e[1].x) / 2;
        a.vy = (e[0].y + e[1].y) / 2;
        a.vz = (e[0].z + e[1].z) / 2;
        ApplyMatrixSV(m0, &a, &a);
        m0->t[0] -= a.vx;
        m0->t[1] -= a.vy;
        m0->t[2] -= a.vz;

        if (D_80135D08_gameFlags & BOXING_GAME_VS_MODE) {
            r = D_80135D40_camRot;
            r.vy -= e[1].facing - e[0].facing;
            RotMatrix(&r, m2);
            r.vx = (e[0].x + e[1].x) / 2;
            r.vy = (e[0].y + e[1].y) / 2;
            r.vz = (e[0].z + e[1].z) / 2;
            ApplyMatrixSV(m2, &r, &r);
            m2->t[0] -= r.vx;
            m2->t[1] -= r.vy;
            m2->t[2] -= r.vz;
            m0->t[2] += 600;
            m2->t[2] += 600;
        }
    }
}
