#include "ctx.h"
#include "game.h"
#include "vehicle.h"

extern Vehicle *D_800B4E84_vehicle;
extern Game D_800EC410_game;
extern s16 D_800F4BF0_boneAngles[];
extern void *D_800EC418_gameOt;
extern u8 D_800E7DC0_projVerts[];
extern u16 D_800AE9D0_rand1;

extern void SpecterFactory_TankReset_801407B4(void);
extern s16 Ground_GetHeight_80043420(s32, s32, s32);
extern void Matrix_FromDirYAxis_80014AA4(SVECTOR *, SVECTOR *, s32, s32);
extern void Model_BuildBoneMats_80015524(Vehicle *, s32);
extern void Model_ProjectVerts_80016A80(Vehicle *);
extern void Model_Draw_80017CF4(void *, u8 *, Vehicle *);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void Effect_Spawn_80069918(s32, s16 *);
extern void Effect_SpawnPuff_8006D5A8(s16 *);

void SpecterFactory_TankIdle_80141128(s32 mode) {
    s16 pos[3];
    Vehicle *tank;
    s32 ground;
    s32 cur;
    u32 hw;
    u32 tmp;

    tank = D_800B4E84_vehicle;

    if (mode == 1) {
        SpecterFactory_TankReset_801407B4();
        return;
    }

    D_800EC410_game.floorIgnoreObj = tank->roomObjIdx;
    ground = Ground_GetHeight_80043420(tank->posX, tank->posY, tank->posZ);
    cur = tank->posY;
    if (cur < ground) {
        if ((ground - cur) > 0x20) {
            tank->posY = cur + 0x20;
        } else {
            tank->posY = ground;
        }

        tank->roomObj->y = tank->posY;
    } else {
        hw = *(u16 *)0x1F8003F8;
        tmp = hw >> 1;
        hw &= 1;
        if (hw != 0) {
            tmp &= 7;
            if (tmp == 0) {
                tank->hp = 0;
            }
        }

        tank->posY = ground;
        tank->roomObj->y = tank->posY;
    }

    tank->rootTrans[0] = tank->posX;
    tank->rootTrans[1] = tank->posY - 0x80;
    tank->rootTrans[2] = tank->posZ;
    Matrix_FromDirYAxis_80014AA4(&tank->dir, &tank->yAxis, tank->boneMats, 0);
    D_800F4BF0_boneAngles[0] = 0;
    D_800F4BF0_boneAngles[1] = 0;
    D_800F4BF0_boneAngles[2] = 0;
    Model_BuildBoneMats_80015524(tank, 1);
    Model_ProjectVerts_80016A80(tank);
    Model_Draw_80017CF4(D_800EC418_gameOt, D_800E7DC0_projVerts, tank);

    if (tank->hp <= 0) {
        Sound_PlaySE_800878D0(0x79);
        Effect_Explosion_8006B450(tank->rootTrans[0], tank->rootTrans[1], tank->rootTrans[2]);
        SpecterFactory_TankReset_801407B4();
        return;
    }

    if (tank->hp < 5) {
        pos[0] = tank->rootTrans[0] + (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80);
        pos[1] = tank->rootTrans[1] - ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 9);
        pos[2] = tank->rootTrans[2] + (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80);
        Effect_Spawn_80069918(7, pos);

        if (tank->hp < 3) {
            Effect_SpawnPuff_8006D5A8(pos);
        }
    }
}
