#include "ctx.h"
#include "boxer.h"

typedef struct {
    u8 pad0[0x14];
    s32 tx;                             // MATRIX.t[0] (translation) of the camera matrix
    s32 ty;                             // MATRIX.t[1] (translation) of the camera matrix
    s32 tz;                             // MATRIX.t[2] (translation) of the camera matrix
} Cfg;

extern s16 D_80135D40_camRot;
extern s16 D_80135D42_camRotY;
//  the rotation z is written through a struct lvalue: as a plain scalar the store
// no longer orders before the gp loads (GCC 2.8.1 MEM_IN_STRUCT alias rule)
typedef struct { s16 v; } RotZ;
extern RotZ D_80135D44_camRotZ;
extern s16 D_80135DE6_orbitYawStep;
extern s16 D_80135DE8_orbitPitch;
extern s16 D_80135DEA_orbitYawBase;
extern Cfg D_801360E0_camMatrix[];
extern Cfg D_80147450_camMatrix2[];
extern Boxer D_80146380_boxers[];
extern void func_8011CF98(s16 *, Cfg *);
extern void func_8011CB08(Cfg *, SVECTOR *, SVECTOR *);

void Boxing_CameraOrbit_8010BC14(void) {
    Cfg *m;
    SVECTOR v;

    m = D_801360E0_camMatrix;
    D_80135D44_camRotZ.v = 0;
    m->ty = 0x6C;
    m->tz = 0x1130;
    m->tx = 0;
    D_80135DE6_orbitYawStep += 3;
    D_80135D40_camRot = D_80135DE8_orbitPitch;
    D_80135D42_camRotY = D_80135DEA_orbitYawBase + D_80135DE6_orbitYawStep;
    func_8011CF98(&D_80135D40_camRot, m);
    D_80147450_camMatrix2[0] = *m;
    v.vy = 0;
    v.vx = (D_80146380_boxers[0].x + D_80146380_boxers[1].x) / 2;
    v.vz = (D_80146380_boxers[0].z + D_80146380_boxers[1].z) / 2;
    func_8011CB08(m, &v, &v);
    m->tx -= v.vx;
    m->ty -= v.vy;
    m->tz -= v.vz;
}
