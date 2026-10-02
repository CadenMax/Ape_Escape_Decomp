#include "ctx.h"
#include "game.h"

typedef struct Foo {
    char unk00[0x14];
    s32 boneMats;                       // 0x14 MATRIX * per bone (Zako.boneMats)
    char unk18[0x70 - 0x18];
} Foo;

extern Foo D_80141380_type26ShotModel[];
extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts;

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void func_80030E80(s32, void *);
extern void Model_PoseBones_800157A0(void *, s32);
extern void Model_ProjectVerts_80016A80(void *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, void *);

void ZakoAI_Type26_DrawShot_8013F38C(s32 idx, s32 scale) {
    s32 scaleVec[3];
    Foo *model;
    s32 s;

    model = &D_80141380_type26ShotModel[idx];
    if (Obj_IsOffscreen_80051430((void *)((u8 *)model + 0x24), 0, 0) == 0) {
        s = scale << 8;
        scaleVec[2] = s;
        scaleVec[1] = s;
        scaleVec[0] = s;
        Matrix_FromDir_8001486C((void *)((u8 *)model + 0x60), model->boneMats);
        func_80030E80(model->boneMats, scaleVec);
        Model_PoseBones_800157A0(model, 3);
        Model_ProjectVerts_80016A80(model);
        Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, model);
    }
}
