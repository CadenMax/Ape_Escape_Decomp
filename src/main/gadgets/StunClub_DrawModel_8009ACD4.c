#include "ctx.h"
#include "gadget.h"
#include "game.h"

typedef struct UnkE9D20 {
    s32 unk0[8];
} UnkE9D20;

extern Game D_800EC410_game;
extern GadgetModel D_800EC120_gadgetModels[];
extern s32 D_800E7DC0_projVerts[];
extern MATRIX D_800F51E4;

extern void Model_ProjectRigid_800161E0(GadgetModel *, UnkE9D20 *, s32 *);
extern void Model_Draw_80017CF4(u32 *, s32 *, GadgetModel *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void Effect_DrawGlowLine_8002022C(s32 *, s32 *, s32, s32);

void StunClub_DrawModel_8009ACD4(MATRIX *mtx, MATRIX *poseMat, s16 stretch) {
    MATRIX clubMtx;
    u32 *ot;
    GadgetModel *p;
    u32 glow;

    p = D_800EC120_gadgetModels;
    ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    clubMtx.m[0][0] = 0x1000;
    clubMtx.m[0][1] = 0;
    clubMtx.m[0][2] = 0;
    clubMtx.m[1][0] = 0;
    clubMtx.m[1][1] = stretch;
    clubMtx.m[1][2] = 0;
    clubMtx.m[2][0] = 0;
    clubMtx.m[2][1] = 0;
    clubMtx.m[2][2] = 0x1000;
    clubMtx.t[0] = 0x10;
    clubMtx.t[1] = 0x4A;
    clubMtx.t[2] = -8;
    Model_ProjectRigid_800161E0(p, (UnkE9D20 *)mtx, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(ot, D_800E7DC0_projVerts, p);
    if (poseMat != 0) {
        func_8002FF70(poseMat, &clubMtx, &D_800F51E4);
    }
    func_8002FF70(mtx, &clubMtx, &clubMtx);
    p += 9;
    Model_ProjectRigid_800161E0(p, (UnkE9D20 *)&clubMtx, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(ot, D_800E7DC0_projVerts, p);
    glow = D_800EC410_game.frame & 0x1F;
    if (glow > 0x10) {
        glow = 0x20 - glow;
    }
    Effect_DrawGlowLine_8002022C(&D_800E7DC0_projVerts[0x10], &D_800E7DC0_projVerts[0x12], glow + 0x18, 0xFF8080);
}
