#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[0x14];
    MATRIX *boneMats;                   // matrix per bone (Room56BossPart.boneMats)
    u8 pad18[0xC];
    s32 posX;                           // position (Room56BossPart.posX)
    s32 posY;                           // Room56BossPart.posY
    s32 posZ;                           // Room56BossPart.posZ
    u8 pad30[0x30];
    SVECTOR dir;                        // facing (Room56BossPart.dir)
} Actor;

typedef struct {
    u8 data[0x4078];
} Buffer;

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;
extern Game D_800EC410_game;
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 RotTransPers(SVECTOR *, s32 *, s32 *, s32 *);
extern void Matrix_FromDir_8001486C(SVECTOR *, MATRIX *);
extern void ScaleMatrix(MATRIX *, void *);
extern void Model_PoseBones_800157A0(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void SpecterLand_Room56Boss_EmitModelTinted_8013D0A0(Buffer *, MATRIX *, Actor *, s32);

s32 SpecterLand_Room56Boss_DrawPart_8013D1FC(Actor *self, void *scale, s32 color) {
    SVECTOR pos;
    s32 screen;
    s32 flags;
    s32 depth;
    s16 x;
    s16 y;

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
    Model_PoseBones_800157A0(self, 3);
    Model_ProjectVerts_80016A80(self);
    SpecterLand_Room56Boss_EmitModelTinted_8013D0A0((Buffer *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, self, color);
    return 0;
}
