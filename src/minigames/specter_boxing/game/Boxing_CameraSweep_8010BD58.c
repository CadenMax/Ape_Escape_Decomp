#include "ctx.h"

typedef struct {
    u8 pad0[0x14];
    s32 tx;                             // MATRIX.t[0] (translation) of the camera matrix
    s32 ty;                             // MATRIX.t[1] (translation) of the camera matrix
    s32 tz;                             // MATRIX.t[2] (translation) of the camera matrix
} Cfg;

extern s16 D_80135D1A_sceneTimer;
extern s16 D_80135DD8_camSweepDone;
extern s16 D_80135D40_camRot;
extern s16 D_80135D42_camRotY;
extern s16 D_80135D44_camRotZ;
extern Cfg D_801360E0_camMatrix;
extern Cfg D_80147450_camMatrix2;
extern void func_8011CF98(s16 *, Cfg *);

void Boxing_CameraSweep_8010BD58(void) {
    s16 w = D_80135D1A_sceneTimer;
    s16 half;
    s16 *p;

    if (!(D_80135D1A_sceneTimer < 0x1C3) || D_80135DD8_camSweepDone != 0) {
        w = 0x1C2;
        D_80135DD8_camSweepDone = 1;
    }
    p = &D_80135D40_camRot;
    half = w >> 1;
    D_80135D40_camRot = 0x15A - half;
    D_80135D42_camRotY = half - 0x7D;
    D_80135D44_camRotZ = 0;
    func_8011CF98(p, &D_801360E0_camMatrix);
    D_80135D42_camRotY = half - 0x7D;
    func_8011CF98(p, &D_80147450_camMatrix2);
    D_80147450_camMatrix2.tx = 0;
    D_801360E0_camMatrix.tx = 0;
    D_80147450_camMatrix2.ty = 0x90;
    D_801360E0_camMatrix.ty = 0x90;
    D_80147450_camMatrix2.tz = 0x11F4 - w * 2;
    D_801360E0_camMatrix.tz = 0x11F4 - w * 2;
}
