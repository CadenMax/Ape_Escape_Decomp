// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_RotMatrix
#include "ctx.h"
#include "boxing.h"

// Declared as returning void and taking r as s16 * (Sony's declaration in libgte.h: MATRIX *RotMatrix(SVECTOR *r,
// MATRIX *m)): the shipped code in this file needs it.
extern void RotMatrix(s16 *, MATRIX *);

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
// set 0 here; nothing reads it
s16 D_80135DE2 = 0;
// set 0 here; nothing reads it
s16 D_80135DE4 = 0;

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135D40_camRot = 0;
s16 D_80135DE6_orbitYawStep = 0;

void Boxing_ResetCamera_80110324(void) {
    D_80135DE2 = 0;
    D_80135DE6_orbitYawStep = 0;
    D_80135DE4 = 0;
    D_80135D44_camRotZ = 0;
    D_80135D42_camRotY = 0;
    D_80135D40_camRot = 0;
    RotMatrix(&D_80135D40_camRot, &D_801360E0_camMatrix);
}
