#include "ctx.h"
#include "game.h"
#include "tvtowerboss.h"

typedef struct {
    u8 data[0x4078];
} Buffer;

extern TVBossActor D_80143D70_bossActors;
extern MATRIX D_800E9F80_boneMat19[2];
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_80030710(s32, MATRIX *);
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
extern void Model_PoseBones_800157A0(TVBossActor *, s32);
extern void Model_ProjectVerts_80016A80(TVBossActor *);
extern void TVTower_EmitModelTinted_8013D290(Buffer *, MATRIX *, TVBossActor *, s32);

s32 TVTower_DrawActorModel_8013E9C8(TVBossActor *actor, void *scale, s32 tint, s32 arg3) {
    SVECTOR pos;
    s32 screen;
    s32 flags;
    s32 depth;
    s16 x;
    s16 y;

    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    pos.vx = actor->posX;
    pos.vy = actor->posY;
    pos.vz = actor->posZ;
    depth = func_80031350(&pos, &screen, &flags, &flags);
    x = screen;
    y = screen >> 16;
    if (x < -0x80 || x > 0x200 ||
        y < -0x80 || y > 0x180 || depth > 0x1000 || depth <= 0) {
        return 0;
    }
    if (arg3 == 0) {
        Matrix_FromDir_8001486C(&actor->dir, actor->boneMats);
        func_80030E80(actor->boneMats, scale);
        Model_PoseBones_800157A0(actor, 3);
    } else {
        TVBossActor *other = &D_80143D70_bossActors;
        Matrix_Identity_8004639C((MATRIX *)0x1F800018);
        func_80030710(other->roll, (MATRIX *)0x1F800018);
        Matrix_FromDir_8001486C(&actor->dir, actor->boneMats);
        func_8002FF70(actor->boneMats, (MATRIX *)0x1F800018, actor->boneMats);
        func_80030E80(actor->boneMats, scale);
        Model_PoseBones_800157A0(other, 3);
        Matrix_RotateY_80014770(D_800EC410_game.frame * 773, &D_800E9F80_boneMat19[0]);
        Matrix_RotateY_80014770(D_800EC410_game.frame * 773, &D_800E9F80_boneMat19[1]);
    }
    Model_ProjectVerts_80016A80(actor);
    TVTower_EmitModelTinted_8013D290((Buffer *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, actor, tint);
    return 0;
}
