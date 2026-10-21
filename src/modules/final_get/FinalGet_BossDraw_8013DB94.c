#include "ctx.h"
#include "finalget.h"
#include "player.h"

typedef struct {
    u8 pad[6];
    u16 vertCount;                      // model header vertex count, read here from Spike's model (D_800EC2A0_player.model, :72), not the boss's, as the rainbow colour count
} CamInfo;

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;
extern FinalGetCtl D_80142320_bossCtl;
extern Player D_800EC2A0_player;
extern u32 *D_800EC418_gameOt;
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 RotTransPers(SVECTOR *, s32 *, s32 *, s32 *);
extern void Matrix_FromDir_8001486C(SVECTOR *, MATRIX *);
extern void ScaleMatrix(MATRIX *, void *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern void memset(void *, s32, s32);
extern void Model_PoseBones_800157A0(FinalGetBoss *, s32);
extern void Model_ProjectVerts_80016A80(FinalGetBoss *);
extern void Model_RainbowColours_8001D4C8(MATRIX *, s32);
extern void Model_DrawRainbow_8001D550(u32 *, MATRIX *, FinalGetBoss *);
extern void FinalGet_DrawModelTinted_8013D0A0(u32 *, MATRIX *, FinalGetBoss *, s32);

s32 FinalGet_BossDraw_8013DB94(FinalGetBoss *self, void *scale, s32 color) {
    SVECTOR pos;
    MATRIX m;
    VECTOR sc;
    s32 screen;
    s32 flags;
    s32 depth;
    s16 x;
    s16 y;
    s32 t;

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    pos.vx = self->posX;
    pos.vy = self->posY;
    pos.vz = self->posZ;
    depth = RotTransPers(&pos, &screen, &flags, &flags);
    x = screen;
    y = screen >> 16;

    if (x < -0x80 || x > 0x200 ||
        y < -0x80 || y > 0x1C8 || depth > 0x1000 || depth <= 0) {
        return 1;
    }

    Matrix_FromDir_8001486C(&self->dir, self->boneMats);
    ScaleMatrix(self->boneMats, scale);

    if (D_80142320_bossCtl.capture != 0) {
        Matrix_Identity_8004639C(&m);
        RotMatrixY(0x71, &m);
        ApplyMatrixSV(&m, &self->dir, &self->dir);

        if (D_80142320_bossCtl.captureRounds == 0) {
            t = D_80142320_bossCtl.captureCount;
            memset(&sc, 0, 0x10);
            sc.vx = 0x1000 - (t << 7);
            sc.vy = (t << 10) + 0x1000;
            sc.vz = 0x1000 - (t << 7);
            ScaleMatrix(self->boneMats, &sc);
            ApplyMatrixSV(&m, &self->dir, &self->dir);
        }
    }

    Model_PoseBones_800157A0(self, 3);
    Model_ProjectVerts_80016A80(self);

    if ((u8)(D_80142320_bossCtl.state - 2) < 3 || D_80142320_bossCtl.capture != 0) {
        Model_RainbowColours_8001D4C8(&D_800E7DC0_projVerts, ((CamInfo *)D_800EC2A0_player.model)->vertCount);
        Model_DrawRainbow_8001D550(D_800EC418_gameOt, &D_800E7DC0_projVerts, self);
        return 0;
    }

    FinalGet_DrawModelTinted_8013D0A0(D_800EC418_gameOt, &D_800E7DC0_projVerts, self, color);
    return 0;
}
