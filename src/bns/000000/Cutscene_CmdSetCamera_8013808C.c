#include "ctx.h"

typedef struct {
    s32 unk0;
    MATRIX unk4;
} UnkArg8013808C;

extern u8 D_800AF180[];
extern MATRIX D_800E7980_viewMatrix;

extern s32 func_8002FB10(s32);
extern void func_8002FF70(void *, MATRIX *, MATRIX *);

void Cutscene_CmdSetCamera_8013808C(s32 arg0, UnkArg8013808C *arg1) {
    MATRIX *dst;

    func_8002FB10(arg1->unk0);
    dst = &D_800E7980_viewMatrix;
    *dst = arg1->unk4;
    func_8002FF70(&D_800AF180, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}
