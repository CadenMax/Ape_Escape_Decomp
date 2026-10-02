#include "ctx.h"

typedef struct {
    s32 geomScreen;                     // projection distance; this variant keeps 0x148 and scales the view by 0x148 / geomScreen instead
    MATRIX mtx;
} Unk80138114;

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;

extern void func_8002FB10(s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_80030E80(MATRIX *, VECTOR *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);

void Cutscene_CmdSetCameraScaled_80138114(s32 cmd, Unk80138114 *args) {
    MATRIX mtx;
    VECTOR scale;
    s32 s;

    func_8002FB10(0x148);
    s = 0x148000 / args->geomScreen;
    scale.vx = s;
    scale.vy = s;
    scale.vz = s;
    Matrix_Identity_8004639C(&mtx);
    func_80030E80(&mtx, &scale);
    D_800E7980_viewMatrix = args->mtx;
    func_8002FF70(&mtx, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
    func_8002FF70(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
