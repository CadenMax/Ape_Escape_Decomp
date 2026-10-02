#include "ctx.h"

typedef struct Inner {
    s32 unk0;
    u16 boneCount;                      // bone count (model header +4)
} Inner;

typedef struct Arg1 {
    Inner *model;                       // model header
} Arg1;

typedef struct Unk20 {
    s32 unk0[8];
} Unk20;

extern Unk20 D_800E7980_viewMatrix;
extern Unk20 D_800E9D40_boneMat1[];

extern void Cutscene_BuildMatrix_801396E4(Unk20 *, s16 *, s32);
extern void func_8002FF70(Unk20 *, Unk20 *, Unk20 *);
extern void Model_ProjectVerts_80016A80(Arg1 *);

void Cutscene_SetBoneMatrices_801397B8(s16 *bones, Arg1 *obj, s32 hasScale) {
    s32 i;
    s32 n = hasScale * 3 + 6;

    for (i = 0; i < obj->model->boneCount; i++, bones += n) {
        Cutscene_BuildMatrix_801396E4(&D_800E9D40_boneMat1[i], bones, hasScale);
        func_8002FF70(&D_800E7980_viewMatrix, &D_800E9D40_boneMat1[i], &D_800E9D40_boneMat1[i]);
    }
    Model_ProjectVerts_80016A80(obj);
}
