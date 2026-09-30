#include "ctx.h"
#include "game.h"

typedef struct UnkArgSub {
    s8 unk0[16];
} UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
    s8 unk4[0xC];
} UnkArg80039E70;

typedef struct UnkE9D20 {
    s32 unk0[8];
} UnkE9D20;

extern Game D_800EC410_game;
extern UnkArg80039E70 D_800EC120_gadgetModels[];
extern s32 D_800E7DC0_projVerts[];
extern MATRIX D_800F51E4;

extern void Model_ProjectRigid_800161E0(UnkArg80039E70 *, UnkE9D20 *, s32 *);
extern void Model_Draw_80017CF4(u32 *, s32 *, UnkArg80039E70 *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void Effect_DrawGlowLine_8002022C(s32 *, s32 *, s32, s32);

void StunClub_DrawModel_8009ACD4(MATRIX *arg0, MATRIX *arg1, s16 arg2) {
    MATRIX sp10;
    u32 *entry;
    UnkArg80039E70 *p;
    u32 val;

    p = D_800EC120_gadgetModels;
    entry = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    sp10.m[0][0] = 0x1000;
    sp10.m[0][1] = 0;
    sp10.m[0][2] = 0;
    sp10.m[1][0] = 0;
    sp10.m[1][1] = arg2;
    sp10.m[1][2] = 0;
    sp10.m[2][0] = 0;
    sp10.m[2][1] = 0;
    sp10.m[2][2] = 0x1000;
    sp10.t[0] = 0x10;
    sp10.t[1] = 0x4A;
    sp10.t[2] = -8;
    Model_ProjectRigid_800161E0(p, (UnkE9D20 *)arg0, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(entry, D_800E7DC0_projVerts, p);
    if (arg1 != 0) {
        func_8002FF70(arg1, &sp10, &D_800F51E4);
    }
    func_8002FF70(arg0, &sp10, &sp10);
    p += 9;
    Model_ProjectRigid_800161E0(p, (UnkE9D20 *)&sp10, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(entry, D_800E7DC0_projVerts, p);
    val = D_800EC410_game.frame & 0x1F;
    if (val > 0x10) {
        val = 0x20 - val;
    }
    Effect_DrawGlowLine_8002022C(&D_800E7DC0_projVerts[0x10], &D_800E7DC0_projVerts[0x12], val + 0x18, 0xFF8080);
}
