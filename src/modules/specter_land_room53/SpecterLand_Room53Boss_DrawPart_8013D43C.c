#include "ctx.h"
#include "room53boss.h"
#include "game.h"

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
extern void Model_PoseBones_800157A0(Room53BossPart *, s32);
extern void Model_ProjectVerts_80016A80(Room53BossPart *);
extern void SpecterLand_Room53Boss_EmitModelTinted_8013D324(Buffer *, MATRIX *, Room53BossPart *, s32);

s32 SpecterLand_Room53Boss_DrawPart_8013D43C(Room53BossPart *part, void *scale, s32 tint) {
    SVECTOR pos;
    s32 screen;
    s32 flags;
    s32 depth;
    s16 x;
    s16 y;

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    pos.vx = part->posX;
    pos.vy = part->posY;
    pos.vz = part->posZ;
    depth = RotTransPers(&pos, &screen, &flags, &flags);
    x = screen;
    y = screen >> 16;

    if (x < -0x80 || x > 0x200 ||
        y < -0x80 || y > 0x1C8 || depth > 0x1000 || depth <= 0) {
        return 1;
    }

    Matrix_FromDir_8001486C(&part->dir, part->boneMats);
    ScaleMatrix(part->boneMats, scale);
    Model_PoseBones_800157A0(part, 3);
    Model_ProjectVerts_80016A80(part);
    SpecterLand_Room53Boss_EmitModelTinted_8013D324((Buffer *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, part, tint);
    return 0;
}
