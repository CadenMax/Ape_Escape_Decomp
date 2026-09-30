#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x14];
    MATRIX *unk14;
    u8 pad18[0xC];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x30];
    SVECTOR unk60;
} Actor;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[6];
    u8 unk8;
    u8 unk9;
    u8 padA[2];
    u16 unkC;
} State;

typedef struct {
    u8 pad[6];
    u16 unk6;
} CamInfo;

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;
extern State D_80142320_bossCtl;
extern Player D_800EC2A0_player;
extern u32 *D_800EC418_gameOt;
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern s32 func_80031350(SVECTOR *, s32 *, s32 *, s32 *);
extern void Matrix_FromDir_8001486C(SVECTOR *, MATRIX *);
extern void func_80030E80(MATRIX *, void *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_800A3820(void *, s32, s32);
extern void Model_PoseBones_800157A0(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void Model_RainbowColours_8001D4C8(MATRIX *, s32);
extern void Model_DrawRainbow_8001D550(u32 *, MATRIX *, Actor *);
extern void FinalGet_DrawModelTinted_8013D0A0(u32 *, MATRIX *, Actor *, s32);

s32 FinalGet_BossDraw_8013DB94(Actor *self, void *scale, s32 color) {
    SVECTOR pos;
    MATRIX m;
    VECTOR sc;
    s32 screen;
    s32 flags;
    s32 depth;
    s16 x;
    s16 y;
    s32 t;

    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    pos.vx = self->unk24;
    pos.vy = self->unk28;
    pos.vz = self->unk2C;
    depth = func_80031350(&pos, &screen, &flags, &flags);
    x = screen;
    y = screen >> 16;
    if (x < -0x80 || x > 0x200 ||
        y < -0x80 || y > 0x1C8 || depth > 0x1000 || depth <= 0) {
        return 1;
    }
    Matrix_FromDir_8001486C(&self->unk60, self->unk14);
    func_80030E80(self->unk14, scale);
    if (D_80142320_bossCtl.unk8 != 0) {
        Matrix_Identity_8004639C(&m);
        func_800308B0(0x71, &m);
        func_800300D0(&m, &self->unk60, &self->unk60);
        if (D_80142320_bossCtl.unk9 == 0) {
            t = D_80142320_bossCtl.unkC;
            func_800A3820(&sc, 0, 0x10);
            sc.vx = 0x1000 - (t << 7);
            sc.vy = (t << 10) + 0x1000;
            sc.vz = 0x1000 - (t << 7);
            func_80030E80(self->unk14, &sc);
            func_800300D0(&m, &self->unk60, &self->unk60);
        }
    }
    Model_PoseBones_800157A0(self, 3);
    Model_ProjectVerts_80016A80(self);
    if ((u8)(D_80142320_bossCtl.unk1 - 2) < 3 || D_80142320_bossCtl.unk8 != 0) {
        Model_RainbowColours_8001D4C8(&D_800E7DC0_projVerts, ((CamInfo *)D_800EC2A0_player.model)->unk6);
        Model_DrawRainbow_8001D550(D_800EC418_gameOt, &D_800E7DC0_projVerts, self);
        return 0;
    }
    FinalGet_DrawModelTinted_8013D0A0(D_800EC418_gameOt, &D_800E7DC0_projVerts, self, color);
    return 0;
}
