#include "ctx.h"

typedef struct Unk80139888Inner {
    s32 unk0;
    u16 boneCount;                      // bone count (model header +4)
} Unk80139888Inner;

typedef struct Unk80139888 {
    Unk80139888Inner *model;            // model header
} Unk80139888;

typedef struct Unk20 {
    s32 unk0[8];
} Unk20;

extern Unk20 D_800E7980_viewMatrix;
extern Unk20 D_800E9D40_boneMat1[];

extern void func_8002FF70(Unk20 *, Unk20 *, Unk20 *);
extern void Model_ProjectVerts_80016A80(Unk80139888 *);

void Cutscene_CopyBoneMatrices_80139888(Unk20 *bones, Unk80139888 *obj) {
    s32 i;

    for (i = 0; i < obj->model->boneCount; i++) {
        func_8002FF70(&D_800E7980_viewMatrix, &bones[i], &D_800E9D40_boneMat1[i]);
    }
    Model_ProjectVerts_80016A80(obj);
}
