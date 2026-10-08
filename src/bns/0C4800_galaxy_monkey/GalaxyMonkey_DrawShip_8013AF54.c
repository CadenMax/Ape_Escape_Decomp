#include "ctx.h"
#include "game.h"

typedef struct Thing {
    char pad0[0x14];
    s32 boneMats;                       // GalaxyBody.boneMats (include/galaxymonkey.h:32)
    char pad18[0x48];
    SVECTOR dir;                        // GalaxyBody.dir (include/galaxymonkey.h:54)
    SVECTOR up;                         // GalaxyBody.up (include/galaxymonkey.h:55)
} Thing;

extern SVECTOR D_800F4BF0_boneAngles[3];
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern void Matrix_FromDirYAxis_80014AA4(SVECTOR *, SVECTOR *, s32, s32);
extern void Model_BuildBoneMats_80015524(Thing *, s32);
extern void Model_ProjectVerts_80016A80(Thing *);
extern void Model_Draw_80017CF4(void *, u8 *, Thing *);

void GalaxyMonkey_DrawShip_8013AF54(Thing *ship) {
    s32 frame;

    Matrix_FromDirYAxis_80014AA4(&ship->dir, &ship->up, ship->boneMats, 0);
    frame = D_800EC410_game.frame;
    D_800F4BF0_boneAngles[0].vx = 0;
    D_800F4BF0_boneAngles[0].vy = frame * 8;
    D_800F4BF0_boneAngles[0].vz = 0;
    D_800F4BF0_boneAngles[1].vx = 0;
    D_800F4BF0_boneAngles[1].vy = frame * 32;
    D_800F4BF0_boneAngles[1].vz = 0;
    D_800F4BF0_boneAngles[2].vx = 0;
    D_800F4BF0_boneAngles[2].vy = -frame * 64;
    D_800F4BF0_boneAngles[2].vz = 0;
    Model_BuildBoneMats_80015524(ship, 1);
    Model_ProjectVerts_80016A80(ship);
    Model_Draw_80017CF4(D_800EC410_game.ot, D_800E7DC0_projVerts, ship);
}
