#include "ctx.h"
#include "player.h"
#include "game.h"
#include "pad.h"
#include "camera.h"
#include "stageobj.h"

typedef struct {
    u8 pad[0x24];
    u16 unk24;
} Unk721D0;

extern StageObj *D_800B4E84_stageObj;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern SVECTOR D_800F4BF0_boneAngles[];
extern MATRIX D_800E7DC0_projVerts;
extern MATRIX D_800E9D20_boneMats;
extern Pad D_800E53E0_pad;
extern CameraCtl D_800E6990_cameraCtl;
extern u16 D_800AE9D0_rand1;
extern s32 D_800E5538_padHeld;
extern MATRIX D_800F47F0_poseMats;
extern s32 D_80144610_shellMuzzle[];
extern s32 D_80144618_gunMuzzle[];
extern SVECTOR D_80144620_shotDir;

extern s32 Ground_HeightAt_800433D0(s32, s32, s32, s16 *);
extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void Matrix_FromDirXZ_80014824(SVECTOR *, MATRIX *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s16 Math_StepToward_800463C4(s32, s32, s32);
extern void Matrix_FromDirUp_80014AA4(SVECTOR *, SVECTOR *, s32, s32);
extern void Model_BuildBoneMats_80015524(StageObj *, s32);
extern void Model_ProjectVerts_80016A80(StageObj *);
extern void Model_Draw_80017CF4(void *, MATRIX *, void *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(void *, MATRIX *, MATRIX *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Effect_SpawnSmoke_8006D5A8(SVECTOR *);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void func_80031250(void *, void *, void *);
extern void PlayerShot_Fire_80085700(void *, SVECTOR *, s32);
extern Unk721D0 *Collision_GetShape_800721D0(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetMode_8007B3D4(s32);
extern void Camera_ClearFollowTimers_8004B85C(void);
extern void Camera_StartSlingshotAim_8004B4D8(void);
extern void Camera_EndRadarView_80048768(void);
extern void Camera_EndSlingshotAim_8004B530(void);

typedef struct { u16 a : 1; u16 b : 3; } Bits;

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// Kind-1 stage object (tank) ridden callback, room 0x42; same code as Specter's Factory's tank.
void TVTower_TankRidden_801428E4(void) {
    SVECTOR v;
    SVECTOR w;
    MATRIX m;
    SVECTOR r;
    SVECTOR d;
    s32 sp50[2];
    StageObj *tank;
    s32 ang;
    s32 t0, t1, t2;
    s32 pressed;

    tank = D_800B4E84_stageObj;
    D_800EC2A0_player.groundY = (s16)Ground_HeightAt_800433D0(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ, &D_800EC2A0_player.slopeX);
    D_800EC2A0_player.prevVelX = (D_800EC2A0_player.moveX << 12) + D_800EC2A0_player.accelX;
    D_800EC2A0_player.prevVelZ = (D_800EC2A0_player.moveZ << 12) + D_800EC2A0_player.accelZ;
    D_800EC2A0_player.prevArea = D_800EC2A0_player.area;
    D_800EC2A0_player.area = Room_AreaAt_80079858(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
    D_800EC2A0_player.velZ = 0;
    D_800EC2A0_player.velX = 0;
    D_800EC2A0_player.stateFlags = 2;
    D_800EC2A0_player.accelY += 0x7000;
    D_800EC2A0_player.velY = D_800EC2A0_player.prevVelY = (D_800EC2A0_player.moveY << 12) + D_800EC2A0_player.accelY;
    D_800EC2A0_player.accelZ = 0;
    D_800EC2A0_player.accelY = 0;
    D_800EC2A0_player.accelX = 0;

    if (D_800E6990_cameraCtl.slingshotAim != 1 && D_800EC2A0_player.groundY <= D_800EC2A0_player.posY) {
        ang = (-D_800E53E0_pad.stick.b[3] + D_800E53E0_pad.stick.b[1]) / 4;
        m.m[0][0] = func_8002FC40(ang);
        m.m[0][1] = 0;
        m.m[0][2] = -func_8002FB70(ang);
        m.m[1][0] = 0;
        m.m[1][1] = 0x1000;
        m.m[1][2] = 0;
        m.m[2][0] = func_8002FB70(ang);
        m.m[2][1] = 0;
        m.m[2][2] = func_8002FC40(ang);
        if (D_800EC410_game.unk815A != 0xB) {
            func_800300D0(&m, &D_800EC2A0_player.dir, &D_800EC2A0_player.dir);
        }
        Matrix_FromDirXZ_80014824(&D_800EC2A0_player.dir, &m);
        v.vy = 0;
        v.vx = 0;
        v.vz = -(D_800E53E0_pad.stick.b[3] + D_800E53E0_pad.stick.b[1]) / 2;
        func_800300D0(&m, &v, &v);
        if (D_800EC410_game.unk815A != 0xB) {
            D_800EC2A0_player.accelX += v.vx << 10;
            D_800EC2A0_player.accelZ += v.vz << 10;
        }
    }
    v.vy = 0x200;
    v.vx = -D_800EC2A0_player.slopeX;
    v.vz = -D_800EC2A0_player.slopeZ;
    func_80030200(&v, &v);
    v.vx = Math_StepToward_800463C4(D_800EC2A0_player.up.vx, v.vx, 0x40);
    v.vy = Math_StepToward_800463C4(D_800EC2A0_player.up.vy, v.vy, 0x40);
    v.vz = Math_StepToward_800463C4(D_800EC2A0_player.up.vz, v.vz, 0x40);
    D_800EC2A0_player.velX += D_800EC2A0_player.accelX;
    D_800EC2A0_player.velY += D_800EC2A0_player.accelY;
    D_800EC2A0_player.velZ += D_800EC2A0_player.accelZ;
    D_800EC2A0_player.moveX = D_800EC2A0_player.velX / 4096;
    D_800EC2A0_player.moveY = D_800EC2A0_player.velY / 4096;
    D_800EC2A0_player.moveZ = D_800EC2A0_player.velZ / 4096;
    D_800EC2A0_player.accelX = D_800EC2A0_player.velX - (D_800EC2A0_player.moveX << 12);
    D_800EC2A0_player.accelY = D_800EC2A0_player.velY - (D_800EC2A0_player.moveY << 12);
    D_800EC2A0_player.accelZ = D_800EC2A0_player.velZ - (D_800EC2A0_player.moveZ << 12);
    D_800EC2A0_player.prevVelX = D_800EC2A0_player.moveX;
    D_800EC2A0_player.prevVelZ = D_800EC2A0_player.moveZ;
    D_800EC2A0_player.prevVelY = D_800EC2A0_player.moveY;
    func_80030200(&v, &D_800EC2A0_player.up);
    if (D_800E6990_cameraCtl.slingshotAim != 1) {
        Matrix_FromDirUp_80014AA4(&D_800EC2A0_player.dir, &D_800EC2A0_player.up, tank->boneMats, 0);
        tank->posX = D_800EC2A0_player.posX;
        tank->posY = D_800EC2A0_player.posY;
        tank->posZ = D_800EC2A0_player.posZ;
        D_800EC2A0_player.rootTrans[0] = tank->rootTrans[0] = D_800EC2A0_player.posX;
        D_800EC2A0_player.rootTrans[1] = tank->rootTrans[1] = D_800EC2A0_player.posY - 0x80;
        D_800EC2A0_player.rootTrans[2] = tank->rootTrans[2] = D_800EC2A0_player.posZ;
        D_800F4BF0_boneAngles[0].vx = 0;
        D_800F4BF0_boneAngles[0].vy = 0;
        D_800F4BF0_boneAngles[0].vz = 0;
        D_800F4BF0_boneAngles[1].vx = 0;
        D_800F4BF0_boneAngles[1].vy = 0;
        D_800F4BF0_boneAngles[1].vz = 0;
        Model_BuildBoneMats_80015524(tank, 3);
        Model_ProjectVerts_80016A80(tank);
        Model_Draw_80017CF4((u8 *)D_800EC410_game.ot + 0x80, &D_800E7DC0_projVerts, tank);
        Matrix_Identity_8004639C(&m);
        m.t[2] = 0x20;
        m.t[1] = -0xC8;
        func_8002FF70(&D_800E9D20_boneMats, &m, &m);
        Model_ProjectRigid_800161E0(tank->extra.subModel, &m, &D_800E7DC0_projVerts);
        Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, tank->extra.subModel);
    }
    if (tank->hp < 5 && D_800E6990_cameraCtl.slingshotAim != 1) {
        r.vx = tank->rootTrans[0] + ((RAND() >> 8) + 0xFF80); r.vy = tank->rootTrans[1] - (RAND() >> 9); r.vz = tank->rootTrans[2] + ((RAND() >> 8) + 0xFF80);
        Effect_Spawn_80069918(7, &r);
        if (tank->hp < 3) {
            Effect_SpawnSmoke_8006D5A8(&r);
        }
    }
    if (D_800EC410_game.unk815A != 0xB) {
        if (D_800E6990_cameraCtl.slingshotAim != 1) {
            if ((D_800E5538_padHeld & 0x400) && tank->unk8C >= 0x1F) {
                func_8002FB20(&D_800F47F0_poseMats);
                func_8002FB50(&D_800F47F0_poseMats);
                func_80031250(D_80144610_shellMuzzle, &v, sp50);
                func_800300D0(&D_800F47F0_poseMats, &D_80144620_shotDir, &w);
                PlayerShot_Fire_80085700(&v, &w, 5);
                tank->unk8C = 0;
            } else {
                tank->unk8C++;
            }
            if ((D_800E5538_padHeld & 0x200) && tank->unk8D >= 6) {
                func_8002FB20(&D_800F47F0_poseMats);
                func_8002FB50(&D_800F47F0_poseMats);
                func_80031250(D_80144618_gunMuzzle, &v, sp50);
                func_800300D0(&D_800F47F0_poseMats, &D_80144620_shotDir, &w);
                PlayerShot_Fire_80085700(&v, &w, 4);
                tank->unk8D = 0;
            } else {
                tank->unk8D++;
            }
        } else {
            d.vx = D_800EC410_game.cameraAt.vx - D_800EC410_game.cameraEye.vx;
            d.vy = D_800EC410_game.cameraAt.vy - D_800EC410_game.cameraEye.vy;
            d.vz = D_800EC410_game.cameraAt.vz - D_800EC410_game.cameraEye.vz;
            func_80030200(&d, &d);
            if ((D_800E5538_padHeld & 0x400) && tank->unk8C >= 0x1F) {
                PlayerShot_Fire_80085700(&tank->rootTrans[0], &d, 5);
                tank->unk8C = 0;
            } else {
                tank->unk8C++;
            }
            if ((D_800E5538_padHeld & 0x200) && tank->unk8D >= 6) {
                PlayerShot_Fire_80085700(&tank->rootTrans[0], &d, 4);
                tank->unk8D = 0;
            } else {
                tank->unk8D++;
            }
        }
    }
    if (D_800EC2A0_player.posY >= D_800EC2A0_player.groundY) {
        u16 h = *(u16 *)0x1F8003F8; u16 k;
        k = h >> 1; h &= 1; k &= 7; if (h && k == 0) {
            tank->hp = 0;
        }
    }
    if ((D_800EC2A0_player.contact >> 28) == 0xB) {
        { s32 n = Collision_GetShape_800721D0(*(u16 *)&D_800EC2A0_player.contact & 0xFFF)->unk24 & 0xF; tank->hp -= n; }
        Sound_PlaySE_800878D0(0x78);
    }
    if (tank->hp <= 0) {
        Player_SetMode_8007B3D4(0);
    } else if (D_800E6990_cameraCtl.slingshotAim != 1 && D_800EC410_game.unk815A != 0xB) {
        pressed = D_800E53E0_pad.held & D_800E53E0_pad.changed;
        if (pressed & 0xA) {
            Player_SetMode_8007B3D4(0);
            Camera_ClearFollowTimers_8004B85C();
        } else if (pressed & 1) {
            Camera_StartSlingshotAim_8004B4D8();
            Camera_EndRadarView_80048768();
        }
    } else {
        if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 1) {
            Camera_EndSlingshotAim_8004B530();
        }
    }
}
