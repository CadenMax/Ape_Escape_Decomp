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

extern UnkF4 D_800F4CF0[];
extern u8 D_800E7980_viewMatrix[];
extern u8 D_800E7DC0_projVerts[];
extern void *D_800EC418_gameOt;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void Matrix_RotateY_80014770(s32, MATRIX *);
extern void func_8002FF70(u8 *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(UnkF4 *, MATRIX *, u8 *);
extern void Model_EnvMapUVsRigid_80016D80(UnkF4 *);
extern void Model_DrawEnvMap_8001CE74(void *, u8 *, UnkF4 *);

void Results_DrawEnvMapModel_80139304(s32 arg0, UnkArg *arg1) {
    MATRIX sp10;
    UnkF4 *ptr;
    u8 *var_s0;

    Matrix_Identity_8004639C(&sp10);
    sp10.t[0] = arg1->unk4;
    sp10.t[1] = arg1->unk6;
    sp10.t[2] = arg1->unk8;
    Matrix_RotateY_80014770(arg1->unk15 << 6, &sp10);
    func_8002FF70(D_800E7980_viewMatrix, &sp10, &sp10);
    ptr = &D_800F4CF0[arg0];
    if (ptr->unk0->unkA != 0) {
        var_s0 = (u8 *)0x1F800080;
    } else {
        var_s0 = D_800E7DC0_projVerts;
    }
    Model_ProjectRigid_800161E0(ptr, &sp10, var_s0);
    Model_EnvMapUVsRigid_80016D80(ptr);
    *(u8 *)0x1F8003F4 = 2;
    Model_DrawEnvMap_8001CE74(D_800EC418_gameOt, var_s0, ptr);
}
