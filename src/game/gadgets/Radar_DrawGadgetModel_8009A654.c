#include "ctx.h"
#include "game.h"

typedef struct UnkArgSub UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *model;                   // GadgetModel.model
    s8 unk4[0xC];
} UnkArg80039E70;

typedef struct UnkE9D20 {
    s32 unk0[8];
} UnkE9D20;

typedef struct UnkEC140 {
    UnkArgSub *model;                   // GadgetModel.model (gadget 2)
    s8 unk4[8];
    s32 verts;                          // GadgetModel.verts
    UnkArg80039E70 unk10[15];
} UnkEC140;

typedef struct Unk9A654 {
    s16 unk0;
    s16 vy;                             // vy of the direction argument (u.radar.dir from Radar_UpdateGadget via Radar_DrawGadget; Pause_Run passes 0 or 0x800; bns.02D000 NewGadget_DrawGadget also calls it); > 0 scales the model at radarModel + 12 by it
} Unk9A654;

extern Game D_800EC410_game;
extern UnkEC140 D_800EC140_radarModel;
extern s32 D_800E7DC0_projVerts[];
extern MATRIX D_800E7980_viewMatrix;

extern void Model_ProjectRigid_800161E0(UnkArg80039E70 *, UnkE9D20 *, s32 *);
extern void Model_Draw_80017CF4(u32 *, s32 *, UnkArg80039E70 *);
extern void SetRotMatrix(s32);
extern void SetTransMatrix(s32);
extern void RotTransSV(s32, SVECTOR *, SVECTOR *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixX(s32, MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_FromDirXZ_80014824(void *, MATRIX *);
extern void memset(void *, s32, s32);
extern void ScaleMatrix(MATRIX *, VECTOR *);

void Radar_DrawGadgetModel_8009A654(MATRIX *mat, s32 poseMat, Unk9A654 *dir, s32 angle) {
    SVECTOR pos;
    MATRIX m;
    VECTOR scale;
    VECTOR tmp;
    SVECTOR flag;
    u32 *entry;
    s32 x;
    s32 y;
    s32 z;

    entry = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    Model_ProjectRigid_800161E0((UnkArg80039E70 *)&D_800EC140_radarModel, (UnkE9D20 *)mat, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(entry, D_800E7DC0_projVerts, (UnkArg80039E70 *)&D_800EC140_radarModel);
    SetRotMatrix(poseMat);
    SetTransMatrix(poseMat);
    RotTransSV(D_800EC140_radarModel.verts + 0x140, &pos, &flag);
    Matrix_Identity_8004639C(&m);
    m.t[0] = 4;
    m.t[1] = 0x80;
    m.t[2] = 4;
    RotMatrixX(angle, &m);
    RotMatrixY(0x400, &m);
    CompMatrix(mat, &m, &m);
    Model_ProjectRigid_800161E0(&D_800EC140_radarModel.unk10[13], (UnkE9D20 *)&m, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(entry, D_800E7DC0_projVerts, &D_800EC140_radarModel.unk10[13]);
    Matrix_Identity_8004639C(&m);
    m.t[0] = 4;
    m.t[1] = 0x80;
    m.t[2] = -0x40;
    RotMatrixX(angle, &m);
    RotMatrixY(-0x400, &m);
    CompMatrix(mat, &m, &m);
    Model_ProjectRigid_800161E0(&D_800EC140_radarModel.unk10[13], (UnkE9D20 *)&m, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(entry, D_800E7DC0_projVerts, &D_800EC140_radarModel.unk10[13]);
    x = pos.vx;
    y = pos.vy;
    z = pos.vz;
    Matrix_FromDirXZ_80014824(dir, &m);

    if (dir->vy > 0) {
        memset(&tmp, 0, 0x10);
        tmp.vx = dir->vy;
        tmp.vy = dir->vy;
        tmp.vz = dir->vy;
        scale = tmp;
        ScaleMatrix(&m, &scale);
    }

    m.t[0] = x;
    m.t[1] = y;
    m.t[2] = z;
    CompMatrix(&D_800E7980_viewMatrix, &m, &m);
    Model_ProjectRigid_800161E0(&D_800EC140_radarModel.unk10[12], (UnkE9D20 *)&m, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(entry, D_800E7DC0_projVerts, &D_800EC140_radarModel.unk10[12]);
    // part 14 is projected but never drawn
    Model_ProjectRigid_800161E0(&D_800EC140_radarModel.unk10[14], (UnkE9D20 *)&m, D_800E7DC0_projVerts);
}
