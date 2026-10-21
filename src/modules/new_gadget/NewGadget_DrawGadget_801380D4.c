#include "ctx.h"
#include "gadget.h"
#include "game.h"

typedef struct BigElem {
    u8 pad[0x4078];
} BigElem;

extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern MATRIX D_800AE920_identityMatrix;
extern s32 D_80138D28_gadgetId;
extern GadgetModel D_800EC120_gadgetModels[];
extern GadgetModel D_800EC190_rcRemoteModel[];
extern s32 D_800E7DC0_projVerts;

extern void RotMatrixZ(s32, MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void MagicPunch_Draw_8007CB40(MATRIX *, s32, s32);
extern void memset(void *, s32, s32);
extern s16 rsin(s32);
extern s16 rcos(s32);
extern void Radar_DrawGadgetModel_8009A654(MATRIX *, MATRIX *, SVECTOR *, s32);
extern void Model_ProjectRigid_800161E0(GadgetModel *, MATRIX *, s32 *);
extern void Model_Draw_80017CF4(void *, s32 *, GadgetModel *);
extern void RotMatrixX(s32, MATRIX *);

// Draws the gadget being handed over (id = D_80138D28_gadgetId, i.e. D_80138CE0_scriptCtl.unk48 at 0x80138CE0 + 0x48, set from the room in NewGadget_Main).
void NewGadget_DrawGadget_801380D4(void) {
    MATRIX m;
    SVECTOR v2;
    SVECTOR v;
    MATRIX m2;
    s32 state;
    BigElem *elem;
    s32 f;

    D_800E7980_viewMatrix = D_800AF180_aspectMatrix;
    m = D_800AE920_identityMatrix;
    m.t[0] = 0x40;
    m.t[1] = 0x10;
    m.t[2] = 0x148;
    state = D_80138D28_gadgetId;
    elem = (BigElem *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    RotMatrixZ(0x8C8, &m);
    RotMatrixY(D_800EC410_game.frame << 4, &m);

    switch (state) {
    case 2:
        f = D_800EC410_game.frame << 6;
        memset(&v, 0, 8);
        v.vx = rsin(f);
        v.vz = rcos(f);
        v2 = v;
        m.t[1] = 0x56;
        m.t[2] = 0x200;
        Radar_DrawGadgetModel_8009A654(&m, &m, &v2, D_800EC410_game.frame << 7);
        return;
    case 7:
        m.t[2] = 0x200;
        Model_ProjectRigid_800161E0(&D_800EC190_rcRemoteModel[0], &m, &D_800E7DC0_projVerts);
        Model_Draw_80017CF4(elem, &D_800E7DC0_projVerts, &D_800EC190_rcRemoteModel[0]);
        m.t[0] += 0x40;
        m.t[1] += 0x40;
        RotMatrixX(0x800, &m);
        Model_ProjectRigid_800161E0(&D_800EC190_rcRemoteModel[4], &m, &D_800E7DC0_projVerts);
        Model_Draw_80017CF4(elem, &D_800E7DC0_projVerts, &D_800EC190_rcRemoteModel[4]);
        return;
    case 5:
        Matrix_Identity_8004639C(&m2);
        m2.t[1] = -0xC8;
        v.vx = 0x400;
        v.vy = 0;
        v.vz = 0;
        RotMatrixZYX(&v, &m2);
        CompMatrix(&m, &m2, &m2);
        MagicPunch_Draw_8007CB40(&m2, 0x555, 0);
        return;
    default:
        Model_ProjectRigid_800161E0(&D_800EC120_gadgetModels[state], &m, &D_800E7DC0_projVerts);
        Model_Draw_80017CF4(elem, &D_800E7DC0_projVerts, &D_800EC120_gadgetModels[state]);
        break;
    }
}
