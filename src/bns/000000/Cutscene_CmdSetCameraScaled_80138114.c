#include "ctx.h"

typedef struct {
    s32 unk0;
    MATRIX mtx;
} Unk80138114;

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180;

extern void func_8002FB10(s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_80030E80(MATRIX *, VECTOR *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);

void Cutscene_CmdSetCameraScaled_80138114(s32 arg0, Unk80138114 *arg1) {
    MATRIX sp10;
    VECTOR scale;
    s32 s;

    func_8002FB10(0x148);
    s = 0x148000 / arg1->unk0;
    scale.vx = s;
    scale.vy = s;
    scale.vz = s;
    Matrix_Identity_8004639C(&sp10);
    func_80030E80(&sp10, &scale);
    D_800E7980_viewMatrix = arg1->mtx;
    func_8002FF70(&sp10, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
    func_8002FF70(&D_800AF180, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
