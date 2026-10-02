#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[0x14];
    MATRIX *boneMats;                   // MATRIX * per bone
    u8 pad18[0xC];
    s32 posX;                           // position x
    s32 posY;                           // position y
    s32 posZ;                           // position z
    u8 pad30[0x30];
    SVECTOR dir;                        // facing
} Actor;

typedef struct {
    u8 data[0x4078];
} Buffer;

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;
extern Game D_800EC410_game;
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern s32 func_80031350(SVECTOR *, s32 *, s32 *, s32 *);
extern void Matrix_FromDir_8001486C(SVECTOR *, MATRIX *);
extern void func_80030E80(MATRIX *, void *);
extern void Model_PoseBones_800157A0(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void SpecterLand_EmitModelTinted_8013D4E0(Buffer *, MATRIX *, Actor *, s32);

s32 SpecterLand_DrawModel_8013D63C(Actor *actor, void *scale, s32 tint) {
    SVECTOR pos;
    s32 screen;
    s32 flags;
    s32 depth;
    s16 x;
    s16 y;

    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    pos.vx = actor->posX;
    pos.vy = actor->posY;
    pos.vz = actor->posZ;
    depth = func_80031350(&pos, &screen, &flags, &flags);
    x = screen;
    y = screen >> 16;
    if (x < -0x80 || x > 0x200 ||
        y < -0x80 || y > 0x1C8 || depth > 0x1000 || depth <= 0) {
        return 1;
    }
    Matrix_FromDir_8001486C(&actor->dir, actor->boneMats);
    func_80030E80(actor->boneMats, scale);
    Model_PoseBones_800157A0(actor, 3);
    Model_ProjectVerts_80016A80(actor);
    SpecterLand_EmitModelTinted_8013D4E0((Buffer *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, actor, tint);
    return 0;
}
