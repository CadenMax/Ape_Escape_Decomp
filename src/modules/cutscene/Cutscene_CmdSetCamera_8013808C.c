#include "ctx.h"

typedef struct {
    s32 geomScreen;                     // projection distance (SetGeomScreen)
    MATRIX view;                        // view matrix
} UnkArg8013808C;

extern u8 D_800AF180_aspectMatrix[];
extern MATRIX D_800E7980_viewMatrix;

extern s32 SetGeomScreen(s32);
extern void CompMatrix(void *, MATRIX *, MATRIX *);

void Cutscene_CmdSetCamera_8013808C(s32 cmd, UnkArg8013808C *args) {
    MATRIX *dst;

    SetGeomScreen(args->geomScreen);
    dst = &D_800E7980_viewMatrix;
    *dst = args->view;
    CompMatrix(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
