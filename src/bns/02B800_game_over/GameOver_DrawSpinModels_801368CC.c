#include "ctx.h"
#include "game.h"

typedef struct {
    u16 unk0;
    s16 unk2;
} AnimEntry;

typedef struct {
    s8 pad0[0x14];
    MATRIX *unk14;
    s8 pad18[0xC];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s8 pad30[0x2C];
    u16 unk5C;
    u16 unk5E;
    s8 pad60[0x10];
    u16 unk70;
    s8 pad72[2];
    AnimEntry *unk74;
} Actor;

extern Actor D_80136F00_models;
extern Game D_800EC410_game;
extern MATRIX D_800E7DC0_projVerts;
extern u8 *D_800B4E24_roomModels;

extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void Model_PoseBones_800157A0(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void Model_Draw_80017CF4(void *, MATRIX *, Actor *);
extern void RoomModel_Project_8001610C(void *, MATRIX *, MATRIX *);
extern void RoomModel_Draw_80017F1C(void *, MATRIX *, void *, s32);
extern s32 func_8002FB70(s32);
extern void func_80030E80(MATRIX *, VECTOR *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);

void GameOver_DrawSpinModels_801368CC(void) {
    MATRIX mtx;
    SVECTOR rot;
    VECTOR scale;
    s32 temp;

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_800EC410_game.frame * 12;
    func_8002FCE0(&rot, D_80136F00_models.unk14);

    D_80136F00_models.unk24 = 0;
    D_80136F00_models.unk28 = 0;
    D_80136F00_models.unk2C = 0;
    D_80136F00_models.unk5C = D_80136F00_models.unk5C + 1;
    if (D_80136F00_models.unk74[D_80136F00_models.unk5E].unk2 < D_80136F00_models.unk5C) {
        D_80136F00_models.unk5C = D_80136F00_models.unk74[(s16)D_80136F00_models.unk70].unk0;
        D_80136F00_models.unk5E = D_80136F00_models.unk70;
    }
    Model_PoseBones_800157A0(&D_80136F00_models, 1);
    Model_ProjectVerts_80016A80(&D_80136F00_models);
    Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, &D_80136F00_models);
    RoomModel_Project_8001610C(D_800B4E24_roomModels, D_80136F00_models.unk14, &D_800E7DC0_projVerts);
    RoomModel_Draw_80017F1C(D_800EC410_game.ot, &D_800E7DC0_projVerts, D_800B4E24_roomModels, 0);

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = -(D_800EC410_game.frame * 64);
    func_8002FCE0(&rot, &mtx);

    temp = func_8002FB70(D_800EC410_game.frame * 128) >> 3;
    scale.vx = 0x1000 - temp;
    scale.vz = 0x1000 - temp;
    scale.vy = temp + 0x1000;
    func_80030E80(&mtx, &scale);

    mtx.t[0] = 0;
    mtx.t[1] = -0x80;
    mtx.t[2] = 0x60;
    func_8002FF70(D_80136F00_models.unk14, &mtx, &mtx);

    RoomModel_Project_8001610C(D_800B4E24_roomModels + 0x20, &mtx, &D_800E7DC0_projVerts);
    RoomModel_Draw_80017F1C(D_800EC410_game.ot, &D_800E7DC0_projVerts, D_800B4E24_roomModels + 0x20, 0);
}
