#include "ctx.h"

extern s16 D_80135DE2; // set 0 here; nothing reads it
extern s16 D_80135DE6_orbitYawStep;
extern s16 D_80135DE4; // set 0 here; nothing reads it
extern s16 D_80135D44_camRotZ;
extern s16 D_80135D42_camRotY;
extern s16 D_80135D40_camRot;
extern MATRIX D_801360E0_camMatrix;
extern void RotMatrix(s16 *, MATRIX *);

void Boxing_ResetCamera_80110324(void) {
    D_80135DE2 = 0;
    D_80135DE6_orbitYawStep = 0;
    D_80135DE4 = 0;
    D_80135D44_camRotZ = 0;
    D_80135D42_camRotY = 0;
    D_80135D40_camRot = 0;
    RotMatrix(&D_80135D40_camRot, &D_801360E0_camMatrix);
}
