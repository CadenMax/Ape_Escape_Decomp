#include "ctx.h"
#include "game.h"

typedef struct Thing {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 pad18[0x0C];
    /* 0x24 */ u8 unk24[0x3C];
    /* 0x60 */ u8 unk60[0x10];
} Thing; /* size 0x70 */

extern Thing D_80141240_type28ShotModel[];
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void func_80030E80(s32, s32 *);
extern void Model_PoseBones_800157A0(Thing *, s32);
extern void Model_ProjectVerts_80016A80(Thing *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, Thing *);

void ZakoAI_Type28_DrawShot_80140024(s32 idx, s32 scale) {
    s32 scaleVec[3];
    Thing *model;

    model = &D_80141240_type28ShotModel[idx];
    if (Obj_IsOffscreen_80051430(model->unk24, 0, 0) == 0) {
        scaleVec[2] = scale << 8;
        scaleVec[1] = scale << 8;
        scaleVec[0] = scale << 8;
        Matrix_FromDir_8001486C(model->unk60, model->unk14);
        func_80030E80(model->unk14, scaleVec);
        Model_PoseBones_800157A0(model, 3);
        Model_ProjectVerts_80016A80(model);
        Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, model);
    }
}
