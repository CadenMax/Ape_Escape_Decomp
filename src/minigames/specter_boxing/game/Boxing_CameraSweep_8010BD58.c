#include "ctx.h"

extern s16 D_80135D1A_sceneTimer;
extern s16 D_80135DD8_camSweepDone;
extern s16 D_80135D40_camRot;
extern s16 D_80135D42_camRotY;
extern s16 D_80135D44_camRotZ;
extern MATRIX D_801360E0_camMatrix;
extern MATRIX D_80147450_camMatrix2;
extern void RotMatrix(s16 *, MATRIX *);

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
    RotMatrix(p, &D_801360E0_camMatrix);
    D_80135D42_camRotY = half - 0x7D;
    RotMatrix(p, &D_80147450_camMatrix2);
    D_80147450_camMatrix2.t[0] = 0;
    D_801360E0_camMatrix.t[0] = 0;
    D_80147450_camMatrix2.t[1] = 0x90;
    D_801360E0_camMatrix.t[1] = 0x90;
    D_80147450_camMatrix2.t[2] = 0x11F4 - w * 2;
    D_801360E0_camMatrix.t[2] = 0x11F4 - w * 2;
}
