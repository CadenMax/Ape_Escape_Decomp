#include "ctx.h"
#include "game.h"

typedef struct UnkArgSub UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
    s8 unk4[0xC];
} UnkArg80039E70;

typedef struct UnkE9D20 {
    s32 unk0[8];
} UnkE9D20;

typedef struct UnkEC140 {
    UnkArgSub *unk0;
    s8 unk4[8];
    s32 unkC;
    UnkArg80039E70 unk10[15];
} UnkEC140;

typedef struct Unk9A654 {
    s16 unk0;
    s16 unk2;
} Unk9A654;

extern Game D_800EC410_game;
extern UnkEC140 D_800EC140_radarModel;
extern s32 D_800E7DC0_projVerts[];
extern MATRIX D_800E7980_viewMatrix;

extern void Model_ProjectRigid_800161E0(UnkArg80039E70 *, UnkE9D20 *, s32 *);
extern void Model_Draw_80017CF4(u32 *, s32 *, UnkArg80039E70 *);
extern void func_8002FB20(s32);
extern void func_8002FB50(s32);
extern void func_80031250(s32, SVECTOR *, SVECTOR *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_80030A50(s32, MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_FromDirXZ_80014824(void *, MATRIX *);
extern void func_800A3820(void *, s32, s32);
extern void func_80030E80(MATRIX *, VECTOR *);

void Radar_DrawGadgetModel_8009A654(MATRIX *arg0, s32 arg1, Unk9A654 *arg2, s32 arg3) {
    SVECTOR sp10;
    MATRIX sp18;
    VECTOR sp38;
    VECTOR sp48;
    SVECTOR sp58;
    u32 *entry;
    s32 x;
    s32 y;
    s32 z;

    entry = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    Model_ProjectRigid_800161E0((UnkArg80039E70 *)&D_800EC140_radarModel, (UnkE9D20 *)arg0, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(entry, D_800E7DC0_projVerts, (UnkArg80039E70 *)&D_800EC140_radarModel);
    func_8002FB20(arg1);
    func_8002FB50(arg1);
    func_80031250(D_800EC140_radarModel.unkC + 0x140, &sp10, &sp58);
    Matrix_Identity_8004639C(&sp18);
    sp18.t[0] = 4;
    sp18.t[1] = 0x80;
    sp18.t[2] = 4;
    func_80030A50(arg3, &sp18);
    func_800308B0(0x400, &sp18);
    func_8002FF70(arg0, &sp18, &sp18);
    Model_ProjectRigid_800161E0(&D_800EC140_radarModel.unk10[13], (UnkE9D20 *)&sp18, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(entry, D_800E7DC0_projVerts, &D_800EC140_radarModel.unk10[13]);
    Matrix_Identity_8004639C(&sp18);
    sp18.t[0] = 4;
    sp18.t[1] = 0x80;
    sp18.t[2] = -0x40;
    func_80030A50(arg3, &sp18);
    func_800308B0(-0x400, &sp18);
    func_8002FF70(arg0, &sp18, &sp18);
    Model_ProjectRigid_800161E0(&D_800EC140_radarModel.unk10[13], (UnkE9D20 *)&sp18, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(entry, D_800E7DC0_projVerts, &D_800EC140_radarModel.unk10[13]);
    x = sp10.vx;
    y = sp10.vy;
    z = sp10.vz;
    Matrix_FromDirXZ_80014824(arg2, &sp18);
    if (arg2->unk2 > 0) {
        func_800A3820(&sp48, 0, 0x10);
        sp48.vx = arg2->unk2;
        sp48.vy = arg2->unk2;
        sp48.vz = arg2->unk2;
        sp38 = sp48;
        func_80030E80(&sp18, &sp38);
    }
    sp18.t[0] = x;
    sp18.t[1] = y;
    sp18.t[2] = z;
    func_8002FF70(&D_800E7980_viewMatrix, &sp18, &sp18);
    Model_ProjectRigid_800161E0(&D_800EC140_radarModel.unk10[12], (UnkE9D20 *)&sp18, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(entry, D_800E7DC0_projVerts, &D_800EC140_radarModel.unk10[12]);
    Model_ProjectRigid_800161E0(&D_800EC140_radarModel.unk10[14], (UnkE9D20 *)&sp18, D_800E7DC0_projVerts);
}
