// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_RotMatrix
#define DECLARES_D_80135D44_camRotZ
#include "ctx.h"
#include "boxer.h"
#include "libgte.h"
#include "boxing.h"

// Declared as returning void and taking r as s16 * (Sony's declaration in libgte.h: MATRIX *RotMatrix(SVECTOR *r,
// MATRIX *m)): the shipped code in this file needs it.
extern void RotMatrix(s16 *, MATRIX *);

//  the rotation z is written through a struct lvalue: as a plain scalar the store
// no longer orders before the gp loads (GCC 2.8.1 MEM_IN_STRUCT alias rule)
typedef struct { s16 v; } RotZ;

// Declared as `RotZ D_80135D44_camRotZ` (boxing.h declares `s16 D_80135D44_camRotZ`): the shipped code in this file
// needs it.
extern RotZ D_80135D44_camRotZ;

void Boxing_CameraOrbit_8010BC14(void) {
    MATRIX *m;
    SVECTOR v;

    m = &D_801360E0_camMatrix;
    D_80135D44_camRotZ.v = 0;
    m->t[1] = 0x6C;
    m->t[2] = 0x1130;
    m->t[0] = 0;
    D_80135DE6_orbitYawStep += 3;
    D_80135D40_camRot = D_80135DE8_orbitPitch;
    D_80135D42_camRotY = D_80135DEA_orbitYawBase + D_80135DE6_orbitYawStep;
    RotMatrix(&D_80135D40_camRot, m);
    D_80147450_camMatrix2 = *m;
    v.vy = 0;
    v.vx = (D_80146380_boxers[0].x + D_80146380_boxers[1].x) / 2;
    v.vz = (D_80146380_boxers[0].z + D_80146380_boxers[1].z) / 2;
    ApplyMatrixSV(m, &v, &v);
    m->t[0] -= v.vx;
    m->t[1] -= v.vy;
    m->t[2] -= v.vz;
}
