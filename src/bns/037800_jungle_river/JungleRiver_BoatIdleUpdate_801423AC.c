#include "ctx.h"
#include "game.h"
#include "stageobj.h"

typedef struct SpadCam {
    char pad00[0x0A]; // 0x00
    u16 y;                              // area box y (Room_AreaAt output +0xA); the box spans y - sizeY (top) to y (base)
    char pad0C[0x04]; // 0x0C
    s16 sizeY;                          // area box sizeY (Room_AreaAt output +0x10)
} SpadCam;

extern StageObj *D_800B4E84_stageObj;
extern Game D_800EC410_game;
extern SVECTOR D_800F4BF0_boneAngles[3];
extern s32 D_800E7DC0_projVerts;

extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern void Matrix_FromDirXZ_80014824(SVECTOR *, s32);
extern s32 func_8002FB70(s32);
extern void Model_BuildBoneMats_80015524(StageObj *, s32);
extern void Model_ProjectVerts_80016A80(StageObj *);
extern void Model_Draw_80017CF4(void *, void *, StageObj *);

// Stage object kind 2 (the boat) when empty: installed as D_800B4E8C_boatIdleCb by StageObj_Init_8009B4AC for level 4 (and 33).
void JungleRiver_BoatIdleUpdate_801423AC(void) {
    StageObj *p;
    s32 ground;
    s32 saved;
    s32 y;
    s32 lim;

    p = D_800B4E84_stageObj;
    ground = Ground_GetHeight_80043420(p->posX, p->posY, p->posZ);
    if (((Room_AreaAt_80079858(p->posX, p->posY, p->posZ) & 0xFFFF) >> 12) == 1) {
        y = p->posY;
        lim = (s16)((SpadCam *)0x1F8003D4)->y - ((SpadCam *)0x1F8003D4)->sizeY;
        p->posY = ((y - lim) < 0x21) ? (lim + 0x20) : (y - 0xC);
        p->savedX = p->posX;
        p->savedY = p->posY;
        p->savedZ = p->posZ;
    } else if (p->posY >= ground) {
        p->posX = p->savedX;
        p->posY = p->savedY;
        p->posZ = p->savedZ;
    }
    Matrix_FromDirXZ_80014824(&p->dir, p->boneMats);
    saved = p->posY;
    p->posY = p->posY + (func_8002FB70(D_800EC410_game.frame << 6) >> 9);
    D_800F4BF0_boneAngles[0].vx = 0;
    D_800F4BF0_boneAngles[0].vy = 0x800;
    D_800F4BF0_boneAngles[0].vz = 0;
    D_800F4BF0_boneAngles[1].vx = 0x400;
    D_800F4BF0_boneAngles[1].vy = 0;
    D_800F4BF0_boneAngles[1].vz = -0x480;
    D_800F4BF0_boneAngles[2].vx = 0x400;
    D_800F4BF0_boneAngles[2].vy = 0;
    D_800F4BF0_boneAngles[2].vz = -0x380;
    Model_BuildBoneMats_80015524(p, 1);
    Model_ProjectVerts_80016A80(p);
    Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, p);
    p->posY = saved;
}
