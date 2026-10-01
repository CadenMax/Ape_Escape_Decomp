#include "ctx.h"

typedef struct UnkE7 {
    u8 unk0[0xA];
    u16 unkA;
} UnkE7;

typedef struct UnkF4 {
    UnkE7 *unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} UnkF4;

typedef struct UnkArg {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA[0xB];
    u8 unk15;
} UnkArg;

extern UnkF4 D_800F4CF0_itemModels[];
extern u8 D_800E7980_viewMatrix[];
extern u8 D_800E7DC0_projVerts[];
extern void *D_800EC418_gameOt;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void Matrix_RotateY_80014770(s32, MATRIX *);
extern void func_8002FF70(u8 *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(UnkF4 *, MATRIX *, u8 *);
extern void Model_EnvMapUVsRigid_80016D80(UnkF4 *);
extern void Model_DrawEnvMap_8001CE74(void *, u8 *, UnkF4 *);

void Results_DrawEnvMapModel_80139304(s32 modelId, UnkArg *obj) {
    MATRIX mtx;
    UnkF4 *ptr;
    u8 *verts;

    Matrix_Identity_8004639C(&mtx);
    mtx.t[0] = obj->unk4;
    mtx.t[1] = obj->unk6;
    mtx.t[2] = obj->unk8;
    Matrix_RotateY_80014770(obj->unk15 << 6, &mtx);
    func_8002FF70(D_800E7980_viewMatrix, &mtx, &mtx);
    ptr = &D_800F4CF0_itemModels[modelId];
    if (ptr->unk0->unkA != 0) {
        verts = (u8 *)0x1F800080;
    } else {
        verts = D_800E7DC0_projVerts;
    }
    Model_ProjectRigid_800161E0(ptr, &mtx, verts);
    Model_EnvMapUVsRigid_80016D80(ptr);
    *(u8 *)0x1F8003F4 = 2;
    Model_DrawEnvMap_8001CE74(D_800EC418_gameOt, verts, ptr);
}
