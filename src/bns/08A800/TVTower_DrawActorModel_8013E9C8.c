#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[0x14];
    MATRIX *unk14;
    u8 pad18[0xC];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x30];
    SVECTOR unk60;
    u8 pad68[0x3C];
    void *unkA4;
} Actor;

typedef struct {
    u8 data[0x4078];
} Buffer;

extern Actor D_80143D70_bossActors;
extern MATRIX D_800E9F80[2];
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_80030710(void *, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_RotateY_80014770(s32, MATRIX *);
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;
extern Game D_800EC410_game;
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern s32 func_80031350(SVECTOR *, s32 *, s32 *, s32 *);
extern void Matrix_FromDir_8001486C(SVECTOR *, MATRIX *);
extern void func_80030E80(MATRIX *, void *);
extern void Model_PoseBones_800157A0(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void TVTower_EmitModelTinted_8013D290(Buffer *, MATRIX *, Actor *, s32);

s32 TVTower_DrawActorModel_8013E9C8(Actor *actor, void *arg1, s32 tint, s32 arg3) {
    SVECTOR pos;
    s32 screen;
    s32 flags;
    s32 depth;
    s16 x;
    s16 y;

    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    pos.vx = actor->unk24;
    pos.vy = actor->unk28;
    pos.vz = actor->unk2C;
    depth = func_80031350(&pos, &screen, &flags, &flags);
    x = screen;
    y = screen >> 16;
    if (x < -0x80 || x > 0x200 ||
        y < -0x80 || y > 0x180 || depth > 0x1000 || depth <= 0) {
        return 0;
    }
    if (arg3 == 0) {
        Matrix_FromDir_8001486C(&actor->unk60, actor->unk14);
        func_80030E80(actor->unk14, arg1);
        Model_PoseBones_800157A0(actor, 3);
    } else {
        Actor *other = &D_80143D70_bossActors;
        Matrix_Identity_8004639C((MATRIX *)0x1F800018);
        func_80030710(other->unkA4, (MATRIX *)0x1F800018);
        Matrix_FromDir_8001486C(&actor->unk60, actor->unk14);
        func_8002FF70(actor->unk14, (MATRIX *)0x1F800018, actor->unk14);
        func_80030E80(actor->unk14, arg1);
        Model_PoseBones_800157A0(other, 3);
        Matrix_RotateY_80014770(D_800EC410_game.frame * 773, &D_800E9F80[0]);
        Matrix_RotateY_80014770(D_800EC410_game.frame * 773, &D_800E9F80[1]);
    }
    Model_ProjectVerts_80016A80(actor);
    TVTower_EmitModelTinted_8013D290((Buffer *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, actor, tint);
    return 0;
}
