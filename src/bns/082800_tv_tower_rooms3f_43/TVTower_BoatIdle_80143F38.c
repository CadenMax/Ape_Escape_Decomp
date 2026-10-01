#include "ctx.h"
#include "game.h"
#include "stageobj.h"

typedef struct HwStruct {
    u16 unk00[5];
    u16 y;                              // area box y (Room_AreaAt output +0xA)
    s16 unk0C[2];
    s16 sizeY;                          // area box sizeY (Room_AreaAt output +0x10)
} HwStruct;

extern StageObj *D_800B4E84_stageObj;
extern Game D_800EC410_game;
extern SVECTOR D_800F4BF0_boneAngles[3];
extern s32 D_800E7DC0_projVerts;

extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern s32 func_8002FB70(s32);
extern void Model_BuildBoneMats_80015524(StageObj *, s32);
extern void Model_ProjectVerts_80016A80(StageObj *);
extern void Model_Draw_80017CF4(s32, void *, StageObj *);

void TVTower_BoatIdle_80143F38(void) {
    StageObj *actor;
    s32 ground;
    s32 base;
    s32 newY;
    s32 savedY;
    HwStruct *hw;

    actor = D_800B4E84_stageObj;
    ground = (s16) Ground_GetHeight_80043420(actor->posX, actor->posY, actor->posZ);
    if (((Room_AreaAt_80079858(actor->posX, actor->posY, actor->posZ) & 0xFFFF) >> 12) == 1) {
        hw = (HwStruct *) 0x1F8003D4;
        base = (s16) hw->y - hw->sizeY;
        if ((actor->posY - base) < 0x21) {
            newY = base + 0x20;
        } else {
            newY = actor->posY - 0xC;
        }
        actor->posY = newY;
        actor->savedX = actor->posX;
        actor->savedY = actor->posY;
        actor->savedZ = actor->posZ;
    } else if (actor->posY >= ground) {
        actor->posX = actor->savedX;
        actor->posY = actor->savedY;
        actor->posZ = actor->savedZ;
    }
    Matrix_FromDirXZ_80014824(&actor->dir, actor->boneMats);
    savedY = actor->posY;
    actor->posY += func_8002FB70(D_800EC410_game.frame << 6) >> 9;
    D_800F4BF0_boneAngles[0].vx = 0;
    D_800F4BF0_boneAngles[0].vy = 0x800;
    D_800F4BF0_boneAngles[0].vz = 0;
    D_800F4BF0_boneAngles[1].vx = 0x400;
    D_800F4BF0_boneAngles[1].vy = 0;
    D_800F4BF0_boneAngles[1].vz = -0x480;
    D_800F4BF0_boneAngles[2].vx = 0x400;
    D_800F4BF0_boneAngles[2].vy = 0;
    D_800F4BF0_boneAngles[2].vz = -0x380;
    Model_BuildBoneMats_80015524(actor, 1);
    Model_ProjectVerts_80016A80(actor);
    Model_Draw_80017CF4((s32)D_800EC410_game.ot, &D_800E7DC0_projVerts, actor);
    actor->posY = savedY;
}
