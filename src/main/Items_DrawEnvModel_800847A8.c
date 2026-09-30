#include "ctx.h"

typedef struct UnkArgSub {
    u8 pad0[0xA];
    u16 unkA;
} UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
    u8 pad4[0xC];
} UnkArg80039E70;

typedef struct Unk800847A8 {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA;
    u8 unkB;
} Unk800847A8;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void Matrix_RotateY_80014770(s32, MATRIX *);
extern void func_8002FF70(void *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(UnkArg80039E70 *, MATRIX *, void *);
extern void Model_EnvMapUVsRigid_80016D80(UnkArg80039E70 *);
extern void Model_DrawEnvMap_8001CE74(void *, void *, UnkArg80039E70 *);

extern u8 D_800E7980_viewMatrix[];
extern u8 D_800E7DC0_projVerts[];
extern UnkArg80039E70 D_800F4CF0[];
extern void *D_800EC418_gameOt;

// Items_Draw's second model path: like Items_DrawModel_800846B0 but draws through Model_EnvMapUVsRigid_80016D80 / Model_DrawEnvMap_8001CE74 (the path Pause_DrawSpinModel uses); used for item types 3, 4, 5 and the coin pickup.
void Items_DrawEnvModel_800847A8(s32 arg0, Unk800847A8 *arg1) {
    MATRIX sp10;
    UnkArg80039E70 *entry;
    void *ptr;

    Matrix_Identity_8004639C(&sp10);
    sp10.t[0] = arg1->unk4;
    sp10.t[1] = arg1->unk6;
    sp10.t[2] = arg1->unk8;
    Matrix_RotateY_80014770(arg1->unkB << 6, &sp10);
    func_8002FF70(D_800E7980_viewMatrix, &sp10, &sp10);
    entry = &D_800F4CF0[arg0];
    if (entry->unk0->unkA != 0) {
        ptr = (void *)0x1F800080;
    } else {
        ptr = D_800E7DC0_projVerts;
    }
    Model_ProjectRigid_800161E0(entry, &sp10, ptr);
    Model_EnvMapUVsRigid_80016D80(entry);
    *(u8 *)0x1F8003F4 = 2;
    Model_DrawEnvMap_8001CE74(D_800EC418_gameOt, ptr, entry);
}
