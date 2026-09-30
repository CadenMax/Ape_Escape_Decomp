#include "ctx.h"
#include "game.h"

typedef struct Thing {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x48];
    SVECTOR unk60;
    SVECTOR unk68;
} Thing;

extern SVECTOR D_800F4BF0_boneAngles[3];
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern void Matrix_FromDirUp_80014AA4(SVECTOR *, SVECTOR *, s32, s32);
extern void Model_BuildBoneMats_80015524(Thing *, s32);
extern void Model_ProjectVerts_80016A80(Thing *);
extern void Model_Draw_80017CF4(void *, u8 *, Thing *);

void GalaxyMonkey_DrawShip_8013AF54(Thing *arg0) {
    s32 x;

    Matrix_FromDirUp_80014AA4(&arg0->unk60, &arg0->unk68, arg0->unk14, 0);
    x = D_800EC410_game.frame;
    D_800F4BF0_boneAngles[0].vx = 0;
    D_800F4BF0_boneAngles[0].vy = x * 8;
    D_800F4BF0_boneAngles[0].vz = 0;
    D_800F4BF0_boneAngles[1].vx = 0;
    D_800F4BF0_boneAngles[1].vy = x * 32;
    D_800F4BF0_boneAngles[1].vz = 0;
    D_800F4BF0_boneAngles[2].vx = 0;
    D_800F4BF0_boneAngles[2].vy = -x * 64;
    D_800F4BF0_boneAngles[2].vz = 0;
    Model_BuildBoneMats_80015524(arg0, 1);
    Model_ProjectVerts_80016A80(arg0);
    Model_Draw_80017CF4(D_800EC410_game.ot, D_800E7DC0_projVerts, arg0);
}
