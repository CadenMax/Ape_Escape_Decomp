#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
} Unk0;

typedef struct {
    Unk0 *unk0;
    s32 unk4;
    s32 unk8;
    SVECTOR *unkC;
} UnkEC120;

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
extern UnkEC120 D_800EC120_gadgetModels[];
extern MATRIX D_800F47F0_poseMats[];
extern SVECTOR D_800B8D28[];
extern s16 D_800AE9C0[];
extern SVECTOR D_800B8C68[2][12];
extern UnkAE990 D_800AE990[];
extern UnkE7DC0 D_800E7DC0_projVerts[];
extern MATRIX D_800E7980_viewMatrix;

extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void func_80031250(SVECTOR *, SVECTOR *, SVECTOR *);

// Smooths 12 points taken from the held gadget's model (D_800EC120_gadgetModels[heldGadget]) over two frames with a downward bias and writes their projections into D_800E7DC0_projVerts. No callers.
void func_8001FBB8(void) {
    SVECTOR avg;
    SVECTOR tmp;
    s32 i;
    s32 cur;
    s32 prev;

    cur = D_800EC410_game.frame & 1;
    func_8002FB20(&D_800F47F0_poseMats[D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget].unk0->unk4]);
    prev = cur ^ 1;
    func_8002FB50(&D_800F47F0_poseMats[D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget].unk0->unk4]);

    for (i = 0; i < 6; i++) {
        func_80031250(&D_800EC120_gadgetModels[D_800EC2A0_player.heldGadget].unkC[D_800AE9C0[i]], &D_800B8D28[i], &tmp);
    }

    for (i = 0; i < 6; i++) {
        D_800B8C68[cur][i].vx = (D_800B8C68[prev][i].vx + D_800B8D28[i].vx) / 2;
        D_800B8C68[cur][i].vy = (D_800B8C68[prev][i].vy + D_800B8D28[i].vy + 0x50) / 2;
        D_800B8C68[cur][i].vz = (D_800B8C68[prev][i].vz + D_800B8D28[i].vz) / 2;
    }

    for (i = 0; i < 6; i++) {
        D_800B8C68[cur][i + 6].vx = (D_800B8C68[prev][i + 6].vx + D_800B8C68[cur][i].vx) / 2;
        D_800B8C68[cur][i + 6].vy = (D_800B8C68[prev][i + 6].vy + D_800B8C68[cur][i].vy + 0x40) / 2;
        D_800B8C68[cur][i + 6].vz = (D_800B8C68[prev][i + 6].vz + D_800B8C68[cur][i].vz) / 2;
    }

    avg.vx = (D_800B8C68[cur][6].vx + D_800B8C68[cur][7].vx + D_800B8C68[cur][8].vx +
              D_800B8C68[cur][9].vx + D_800B8C68[cur][10].vx + D_800B8C68[cur][11].vx) / 6;
    avg.vy = (D_800B8C68[cur][6].vy + D_800B8C68[cur][7].vy + D_800B8C68[cur][8].vy +
              D_800B8C68[cur][9].vy + D_800B8C68[cur][10].vy + D_800B8C68[cur][11].vy) / 6;
    avg.vz = (D_800B8C68[cur][6].vz + D_800B8C68[cur][7].vz + D_800B8C68[cur][8].vz +
              D_800B8C68[cur][9].vz + D_800B8C68[cur][10].vz + D_800B8C68[cur][11].vz) / 6;

    for (i = 6; i < 12; i++) {
        D_800B8C68[cur][i].vx = ((D_800B8C68[cur][i].vx * 2) + avg.vx) / 3;
        D_800B8C68[cur][i].vy = ((D_800B8C68[cur][i].vy * 2) + avg.vy) / 3;
        D_800B8C68[cur][i].vz = ((D_800B8C68[cur][i].vz * 2) + avg.vz) / 3;
    }

    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);

    for (i = 0; i < 12; i++) {
        gte_ldv0(&D_800B8C68[cur][i]);
        gte_rtps();
        gte_stsxy(&D_800E7DC0_projVerts[D_800AE990[i].unk0].xy);
        gte_stsz(&D_800E7DC0_projVerts[D_800AE990[i].unk0].z);
    }
}
