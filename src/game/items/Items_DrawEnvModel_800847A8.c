#include "ctx.h"

typedef struct UnkArgSub {
    u8 pad0[0xA];
    u16 unkA;
} UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *model;                   // model header (RigidModelHdr *); same 0x10-byte entry layout as GadgetModel
    u8 pad4[0xC];
} UnkArg80039E70;

typedef struct Unk800847A8 {
    u8 pad0[4];
    s16 x;                              // x
    s16 y;                              // y
    s16 z;                              // z
    u8 padA;
    u8 rotY;                            // Y rotation, << 6
} Unk800847A8;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void Matrix_RotateY_80014770(s32, MATRIX *);
extern void CompMatrix(void *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(UnkArg80039E70 *, MATRIX *, void *);
extern void Model_EnvMapUVsRigid_80016D80(UnkArg80039E70 *);
extern void Model_DrawEnvMap_8001CE74(void *, void *, UnkArg80039E70 *);

extern u8 D_800E7980_viewMatrix[];
extern u8 D_800E7DC0_projVerts[];
extern UnkArg80039E70 D_800F4CF0_itemModels[];
extern void *D_800EC418_gameOt;

// Items_Draw's second model path: like Items_DrawModel_800846B0 but draws through Model_EnvMapUVsRigid_80016D80 / Model_DrawEnvMap_8001CE74 (the path Pause_DrawWobbleModel_800829C0 uses); used for item types 3, 4, 5 and the rising coin D_800BF360_risingCoin.
void Items_DrawEnvModel_800847A8(s32 model, Unk800847A8 *item) {
    MATRIX mtx;
    UnkArg80039E70 *entry;
    void *verts;

    Matrix_Identity_8004639C(&mtx);
    mtx.t[0] = item->x;
    mtx.t[1] = item->y;
    mtx.t[2] = item->z;
    Matrix_RotateY_80014770(item->rotY << 6, &mtx);
    CompMatrix(D_800E7980_viewMatrix, &mtx, &mtx);
    entry = &D_800F4CF0_itemModels[model];
    if (entry->model->unkA != 0) {
        verts = (void *)0x1F800080;
    } else {
        verts = D_800E7DC0_projVerts;
    }

    Model_ProjectRigid_800161E0(entry, &mtx, verts);
    Model_EnvMapUVsRigid_80016D80(entry);
    *(u8 *)0x1F8003F4 = 2;
    Model_DrawEnvMap_8001CE74(D_800EC418_gameOt, verts, entry);
}
