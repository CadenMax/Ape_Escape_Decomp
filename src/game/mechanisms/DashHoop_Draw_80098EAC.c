#include "ctx.h"
#include "gadget.h"
#include "game.h"

extern Gadgets D_800F51E0_gadgets;
extern GadgetModel D_800EC120_gadgetModels[];
extern MATRIX D_800E9D20_boneMats[];
extern MATRIX D_800F47F0_poseMats[];
extern MATRIX D_800E7980_viewMatrix;
extern s32 D_800E7DC0_projVerts[];
extern Game D_800EC410_game;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_RotateY_80014770(s32, MATRIX *);
extern void ScaleMatrixL(MATRIX *, VECTOR *);
extern void Model_ProjectRigid_800161E0(GadgetModel *, MATRIX *, s32 *);
extern void Model_Draw_80017CF4(u32 *, s32 *, GadgetModel *);

typedef struct {
    u8 pad0[0x18];
    VECTOR v;
    MATRIX m;
} Scr;

// Draws the Dash Hoop (called from DashHoop_Update_800987C0): model 4 on the right-stick
// offset while idle, model 12 spun by the frame counter and scaled by the charge while dashing. While dashing a green
// ring is seen round Spike; it stays when DashHoop_UpdateRingGlow is stubbed (2026-10-09-ingame-tests-round3 R0, hoop-stub), so it is this model's; the help text calls it a shield: "Spin the Dash Hoop round and round to create a shield" (PAL .bin 0xC9E20).
void DashHoop_Draw_80098EAC(void) {
    Scr *sc = (Scr *)0x1F800000;
    Gadgets *g = &D_800F51E0_gadgets;
    GadgetModel *m;
    s32 scale;

    switch (g->u.dashHoop.dashing) {
    case 0:
        Matrix_Identity_8004639C(&sc->m);
        sc->m.t[0] = g->u.dashHoop.stickX;
        sc->m.t[1] = 0;
        sc->m.t[2] = g->u.dashHoop.stickZ;
        CompMatrix(&sc->m, &D_800F47F0_poseMats[D_800EC120_gadgetModels[4].model->bone], &sc->m);
        CompMatrix(&D_800E7980_viewMatrix, &sc->m, &sc->m);
        m = &D_800EC120_gadgetModels[4];
        break;
    case 1:
        sc->m = D_800E9D20_boneMats[D_800EC120_gadgetModels[4].model->bone];
        Matrix_RotateY_80014770(D_800EC410_game.frame * 250, &sc->m);
        scale = (g->u.dashHoop.charge << 2) + 0x1000;
        m = &D_800EC120_gadgetModels[12];
        sc->v.vx = scale;
        sc->v.vy = scale;
        sc->v.vz = scale;
        ScaleMatrixL(&sc->m, &sc->v);
        break;
    }

    Model_ProjectRigid_800161E0(m, &sc->m, D_800E7DC0_projVerts);
    Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, m);
}
