#include "ctx.h"
#include "game.h"
#include "stageobj.h"

typedef struct HwBlk {
    /* 0x00 */ u8 pad00[0xA];
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u8 pad0C[4];
    /* 0x10 */ s16 unk10;
} HwBlk;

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
extern void Model_Draw_80017CF4(void *, s32 *, StageObj *);

void IcicleCave_BoatIdle_8014163C(void) {
    StageObj *obj;
    s32 lim;
    s32 base;
    s32 saved;
    s32 y;

    obj = D_800B4E84_stageObj;
    lim = Ground_GetHeight_80043420(obj->posX, obj->posY, obj->posZ);
    if ((s32) ((Room_AreaAt_80079858(obj->posX, obj->posY, obj->posZ) & 0xFFFF) >> 12) == 1) {
        y = obj->posY;
        base = (s16) ((HwBlk *) 0x1F8003D4)->unkA - ((HwBlk *) 0x1F8003D4)->unk10;
        if ((y - base) > 0x20) {
            obj->posY = y - 0xC;
        } else {
            obj->posY = base + 0x20;
        }
        obj->savedX = obj->posX;
        obj->savedY = obj->posY;
        obj->savedZ = obj->posZ;
    } else if (obj->posY >= lim) {
        obj->posX = obj->savedX;
        obj->posY = obj->savedY;
        obj->posZ = obj->savedZ;
    }

    Matrix_FromDirXZ_80014824(&obj->dir, obj->boneMats);
    saved = obj->posY;
    obj->posY += func_8002FB70(D_800EC410_game.frame << 6) >> 9;

    D_800F4BF0_boneAngles[0].vx = 0;
    D_800F4BF0_boneAngles[0].vy = 0x800;
    D_800F4BF0_boneAngles[0].vz = 0;
    D_800F4BF0_boneAngles[1].vx = 0x400;
    D_800F4BF0_boneAngles[1].vy = 0;
    D_800F4BF0_boneAngles[1].vz = -0x480;
    D_800F4BF0_boneAngles[2].vx = 0x400;
    D_800F4BF0_boneAngles[2].vy = 0;
    D_800F4BF0_boneAngles[2].vz = -0x380;

    Model_BuildBoneMats_80015524(obj, 1);
    Model_ProjectVerts_80016A80(obj);
    Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, obj);
    obj->posY = saved;
}
