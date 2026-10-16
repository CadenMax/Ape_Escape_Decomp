#include "ctx.h"
#include "gadget.h"
#include "player.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} UnkAE990;

typedef struct {
    DVECTOR xy;
    s32 z;
} UnkE7DC0;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern GadgetModel D_800EC120_gadgetModels[];
extern MATRIX D_800F47F0_poseMats[];
extern SVECTOR D_800B8D28_heldGadgetPts[];
extern s16 D_800AE9C0_heldGadgetVertIdx[];
extern SVECTOR D_800B8C68_heldGadgetSmoothPts[2][12];
extern UnkAE990 D_800AE990_heldGadgetProjSlots[];
extern UnkE7DC0 D_800E7DC0_projVerts[];
extern MATRIX D_800E7980_viewMatrix;

extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void RotTransSV(SVECTOR *, SVECTOR *, SVECTOR *);

// Takes 6 vertices of the held gadget's model (D_800EC120_gadgetModels[heldGadget]), averages them with last frame's (+0x50 on y), derives 6 trailing points (averaged with last frame's, +0x40 on y, pulled 1/3 toward their centre) and writes the 12 projections into D_800E7DC0_projVerts. No callers.
void Gadget_SmoothAndProjectHeldPts_8001FBB8(void) {
    SVECTOR avg;
    SVECTOR tmp;
    s32 i;
    s32 cur;
    s32 prev;

    cur = D_800EC410_game.frame & 1;
    SetRotMatrix(&D_800F47F0_poseMats[D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget].model->bone]);
    prev = cur ^ 1;
    SetTransMatrix(&D_800F47F0_poseMats[D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget].model->bone]);

    for (i = 0; i < 6; i++) {
        RotTransSV(&D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget].verts[D_800AE9C0_heldGadgetVertIdx[i]], &D_800B8D28_heldGadgetPts[i], &tmp);
    }

    for (i = 0; i < 6; i++) {
        D_800B8C68_heldGadgetSmoothPts[cur][i].vx = (D_800B8C68_heldGadgetSmoothPts[prev][i].vx + D_800B8D28_heldGadgetPts[i].vx) / 2;
        D_800B8C68_heldGadgetSmoothPts[cur][i].vy = (D_800B8C68_heldGadgetSmoothPts[prev][i].vy + D_800B8D28_heldGadgetPts[i].vy + 0x50) / 2;
        D_800B8C68_heldGadgetSmoothPts[cur][i].vz = (D_800B8C68_heldGadgetSmoothPts[prev][i].vz + D_800B8D28_heldGadgetPts[i].vz) / 2;
    }

    for (i = 0; i < 6; i++) {
        D_800B8C68_heldGadgetSmoothPts[cur][i + 6].vx = (D_800B8C68_heldGadgetSmoothPts[prev][i + 6].vx + D_800B8C68_heldGadgetSmoothPts[cur][i].vx) / 2;
        D_800B8C68_heldGadgetSmoothPts[cur][i + 6].vy = (D_800B8C68_heldGadgetSmoothPts[prev][i + 6].vy + D_800B8C68_heldGadgetSmoothPts[cur][i].vy + 0x40) / 2;
        D_800B8C68_heldGadgetSmoothPts[cur][i + 6].vz = (D_800B8C68_heldGadgetSmoothPts[prev][i + 6].vz + D_800B8C68_heldGadgetSmoothPts[cur][i].vz) / 2;
    }

    avg.vx = (D_800B8C68_heldGadgetSmoothPts[cur][6].vx + D_800B8C68_heldGadgetSmoothPts[cur][7].vx + D_800B8C68_heldGadgetSmoothPts[cur][8].vx +
              D_800B8C68_heldGadgetSmoothPts[cur][9].vx + D_800B8C68_heldGadgetSmoothPts[cur][10].vx + D_800B8C68_heldGadgetSmoothPts[cur][11].vx) / 6;
    avg.vy = (D_800B8C68_heldGadgetSmoothPts[cur][6].vy + D_800B8C68_heldGadgetSmoothPts[cur][7].vy + D_800B8C68_heldGadgetSmoothPts[cur][8].vy +
              D_800B8C68_heldGadgetSmoothPts[cur][9].vy + D_800B8C68_heldGadgetSmoothPts[cur][10].vy + D_800B8C68_heldGadgetSmoothPts[cur][11].vy) / 6;
    avg.vz = (D_800B8C68_heldGadgetSmoothPts[cur][6].vz + D_800B8C68_heldGadgetSmoothPts[cur][7].vz + D_800B8C68_heldGadgetSmoothPts[cur][8].vz +
              D_800B8C68_heldGadgetSmoothPts[cur][9].vz + D_800B8C68_heldGadgetSmoothPts[cur][10].vz + D_800B8C68_heldGadgetSmoothPts[cur][11].vz) / 6;

    for (i = 6; i < 12; i++) {
        D_800B8C68_heldGadgetSmoothPts[cur][i].vx = ((D_800B8C68_heldGadgetSmoothPts[cur][i].vx * 2) + avg.vx) / 3;
        D_800B8C68_heldGadgetSmoothPts[cur][i].vy = ((D_800B8C68_heldGadgetSmoothPts[cur][i].vy * 2) + avg.vy) / 3;
        D_800B8C68_heldGadgetSmoothPts[cur][i].vz = ((D_800B8C68_heldGadgetSmoothPts[cur][i].vz * 2) + avg.vz) / 3;
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);

    for (i = 0; i < 12; i++) {
        gte_ldv0(&D_800B8C68_heldGadgetSmoothPts[cur][i]);
        gte_rtps();
        gte_stsxy(&D_800E7DC0_projVerts[D_800AE990_heldGadgetProjSlots[i].unk0].xy);
        gte_stsz(&D_800E7DC0_projVerts[D_800AE990_heldGadgetProjSlots[i].unk0].z);
    }
}
