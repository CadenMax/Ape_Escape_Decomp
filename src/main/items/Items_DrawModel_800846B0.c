#include "ctx.h"
#include "game.h"

typedef struct UnkArgSub {
    s8 unk0[0xA];
    u16 unkA;
} UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
    s8 unk4[0xC];
} UnkArg80039E70;

typedef struct Unk800847A8 {
    s8 unk0[4];
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s8 unkA;
    u8 unkB;
} Unk800847A8;

typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;

extern s32 D_800E7980_viewMatrix[];
extern s32 D_800E7DC0_projVerts[];
extern UnkArg80039E70 D_800F4CF0_itemModels[];
extern Game D_800EC410_game;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void Matrix_RotateY_80014770(s32, MATRIX *);
extern void func_8002FF70(s32 *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(UnkArg80039E70 *, MATRIX *, s32 *);
extern void Model_Draw_80017CF4(UnkEC410Entry *, s32 *, UnkArg80039E70 *);

void Items_DrawModel_800846B0(s32 model, Unk800847A8 *item) {
    MATRIX mtx;
    UnkArg80039E70 *entry;
    s32 *verts;

    Matrix_Identity_8004639C(&mtx);
    mtx.t[0] = item->unk4;
    mtx.t[1] = item->unk6;
    mtx.t[2] = item->unk8;
    Matrix_RotateY_80014770(item->unkB << 6, &mtx);
    func_8002FF70(D_800E7980_viewMatrix, &mtx, &mtx);
    entry = &D_800F4CF0_itemModels[model];
    if (entry->unk0->unkA != 0) {
        verts = (s32 *)0x1F800080;
    } else {
        verts = D_800E7DC0_projVerts;
    }
    Model_ProjectRigid_800161E0(entry, &mtx, verts);
    Model_Draw_80017CF4((UnkEC410Entry *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, verts, entry);
}
