#include "ctx.h"
#include "game.h"

typedef struct {
    u8  pad_00[0x3C4];
    s16 clutOffset;                     // scratchpad draw block 0x1F8003C4
    s16 uvOffset;                       // scratchpad draw block 0x1F8003C6
    u8  pad_3C8[0x2C];
    u8  emitFlags;                      // scratchpad draw block 0x1F8003F4
} Scratch;

extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;

extern void Matrix_Identity_8004639C(MATRIX *m);
extern void func_80030BF0(void *a, MATRIX *m);
extern void func_8002FF70(MATRIX *a, MATRIX *b, MATRIX *c);
extern void Model_ProjectRigid_800161E0(void *a, MATRIX *m, MATRIX *n);
extern void Model_EnvMapUVsRigid_80016D80(void *a);
extern void Model_DrawEnvMap_8001CE74(void *a, MATRIX *m, void *c);

// Like LevelSelect_DrawModel_801376F0 but draws through a different main-EXE path
// (Model_ProjectRigid_800161E0 / Model_DrawEnvMap_8001CE74); used for the spinning centre model.
void LevelSelect_DrawEnvMapModel_80137848(SVECTOR *pos, void *rot, void *model) {
    MATRIX m;
    Scratch *sp = (Scratch *)0x1F800000;

    sp->emitFlags = 1;
    sp->uvOffset = 0;
    sp->clutOffset = 0;
    Matrix_Identity_8004639C(&m);
    m.t[2] = pos->vz;
    m.t[0] = pos->vx;
    m.t[1] = pos->vy;
    func_80030BF0(rot, &m);
    func_8002FF70(&D_800E7980_viewMatrix, &m, &m);
    Model_ProjectRigid_800161E0(model, &m, &D_800E7DC0_projVerts);
    Model_EnvMapUVsRigid_80016D80(model);
    Model_DrawEnvMap_8001CE74(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, model);
}
