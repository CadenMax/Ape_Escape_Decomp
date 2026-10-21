#include "ctx.h"
#include "player.h"
#include "room46boss.h"

typedef struct {
    u8 pad[0x24];
    s16 unk24;
} Hit;

typedef struct {
    u8 pad[4];
    s16 x;
    s16 y;
    s16 z;
} Pos4;

extern Room46BossBody D_80142260_bossBody;
extern Room46BossWeakPoint D_801422F8_weakPoint;
extern s32 D_8014231C_weakPointShape;
extern Room46BossCtl D_80141880_bossCtl;
extern u8 D_80141881_bossState;
extern s32 D_8014188C_stateTimer;
extern s32 D_80141890_farTimer;
extern Player D_800EC2A0_player;
extern s32 D_800EC2C4_playerPosX;
extern u16 D_800AE9D0_rand1;
extern s16 D_800E6A7E_zako0Status;
extern Pos4 D_80142730_chargeHitPoint;
extern u8 D_80141708_chargeStartRing[];
extern u8 D_80141640_effectScripts[];
extern u8 D_80141660_jetRing[];
extern u8 D_80141858_jetTexture[];
extern u8 D_801416B4_crashRing[];
extern u8 D_80141804_deathRings[];
extern u8 D_8014175C_hitRing[];
extern u8 D_800B4E48_playerBodyPoint[];

extern void SpecterLand_Room46Boss_SetState_8013EF00(s32);
extern void SpecterLand_Room46Boss_SetAnim_8013EF0C(Room46BossBody *, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void SpecterLand_Room46Boss_MissileFire_8013F5A8(SVECTOR *);
extern void SpecterLand_Room46Boss_SeekerSpawn_8013E1D0(SVECTOR *, s32, s32);
extern void SpecterLand_Room46Boss_ToIdle_8013EE74(void);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, void *);
extern void Camera_Shake_80048A20(s32);
extern void SpecterLand_Room46Boss_LoopSEStop_8013DF60(s32);
extern void SpecterLand_Room46Boss_LoopSEStart_8013DF38(s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern s32 VectorNormalSS(void *, void *);
extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, void *, s32);
extern void SpecterLand_Room46Boss_DebrisBurst_8013D8E4(SVECTOR *);
extern void SpecterLand_AddHitSphere_8013D890(Pos4 *, Room46BossBody *, s32, s32);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void *memset(void *, s32, s32);
extern void SpecterLand_Room46Boss_FlungDriverLaunch_8013EC94(s16, s16, s16);
extern void Effect_GroundImpact_8006B5D0(s16, s16, s16);
extern void SpecterLand_ScreenFlash_8013F954(u32);
extern void Collision_Remove_80072078(void *);
extern void SpecterLand_Room46Boss_RumbleHigh_8013DE6C(void);
extern void SpecterLand_Room46Boss_RumbleLow_8013DE44(void);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);
extern void SpecterLand_Room46Boss_Draw_8013EFCC(Room46BossBody *);
extern void SpecterLand_Room46Boss_StepAnim_8013EF44(Room46BossBody *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern Hit *Collision_GetShape_800721D0(s32);
extern s32 Collision_GetType_80072214(s32);
extern void SpecterLand_Room46Boss_SeekersClear_8013E1AC(void);
extern void Player_SetMode_8007B3D4(s32);
extern void SpecterLand_Room46Boss_RumbleHit_8013DE1C(void);
extern void SpecterLand_Room46Boss_DebrisUpdate_8013DA4C(void);
extern void SpecterLand_Room46Boss_FlungDriverUpdate_8013ECD4(void);
extern void SpecterLand_Room46Boss_MissilesUpdate_8013F6F8(void);
extern void SpecterLand_Room46Boss_SeekersUpdate_8013E2BC(void);
extern void SpecterLand_Room46Boss_PushSpike_8013F0E0(void);

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// Room 0x46 boss (boss update hook 4): fires missile volleys and homing seekers and charges into the wall at z -0xE80; a hit on the weak point D_801422F8_weakPoint in the states after the crash (0xE, 0x10), by an attack whose word is not 0xDxx/0xFxx, costs 1 of its 5 hp.
void SpecterLand_Room46Boss_Update_8013FA2C(void) {
    SVECTOR v18;
    SVECTOR *pv;
    SVECTOR v20;
    SVECTOR v28;
    SVECTOR v30;
    SVECTOR v38;
    SVECTOR v40;
    SVECTOR v48;
    SVECTOR v50;
    SVECTOR v58;
    SVECTOR v60;
    SVECTOR v68;
    SVECTOR v70;
    SVECTOR v78;
    SVECTOR v80;
    SVECTOR v88;
    SVECTOR v90;
    SVECTOR v98;
    MATRIX mA0;
    Room46BossBody *o;
    Room46BossWeakPoint *q;
    Hit *h;
    s32 i;
    s32 t;
    s32 k;
    s32 d;

    o = &D_80142260_bossBody;
    if (o->active == 0) {
        return;
    }

    if (D_80141880_bossCtl.dormant == 0 && D_800EC2A0_player.posZ >= -0x11F7 && D_800EC2A0_player.posX >= -0x180
        && (D_80141880_bossCtl.state == 1 || D_80141880_bossCtl.state == 0xC)) {
        D_80141880_bossCtl.farTimer++;
    } else {
        D_80141890_farTimer = 0;
    }

    switch (D_80141881_bossState) {
    case 0:
        break;
    case 1:
        o->dir.vz = 0x1000;
        o->spin = 0;
        o->dir.vx = 0;
        o->dir.vy = 0;
        o->posZ = -0x1B40;

        if (D_80141880_bossCtl.farTimer >= 0x32 && D_80141880_bossCtl.attacks > 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(0xC);
            D_80141880_bossCtl.stateTimer = 0x3C;
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 1);
            o->animHold = 1;
            v18.vx = o->posX;
            v18.vy = o->posY - 0xC4;
            v18.vz = o->posZ - 0x1CC;
            Effect_SpawnRings_800702E4(&v18, D_80141708_chargeStartRing, 1, 0, &o->dir);
            Sound_PlaySE_800878D0(0xAC);
        }

        if (D_80141880_bossCtl.idleTimer != 0 && --D_80141880_bossCtl.idleTimer != 0) {
            break;
        }

        if (D_80141880_bossCtl.attacks != 0 && D_80141880_bossCtl.farTimer >= 0x19) {
            break;
        }

        if (D_80141880_bossCtl.attacks == 0 || ((RND() >> 8) & 3) == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(7);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0x11);
            Sound_PlaySE_800878D0(0xB3);
        } else {
            SpecterLand_Room46Boss_SetState_8013EF00(2);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0xB);
            Sound_PlaySE_800878D0(0xB4);
        }

        D_80141880_bossCtl.idleTimer = 0x1E;
        D_80141880_bossCtl.itemDropped = 0;
        D_80141880_bossCtl.attacks++;
        break;
    case 2:
        if (o->animPlaying == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(3);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0xE);
        }
        break;
    case 3:
        if (o->animPlaying == 0) {
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0xF);
            o->animHold = 1;
            SpecterLand_Room46Boss_SetState_8013EF00(4);
            D_8014188C_stateTimer = 0x5A;
        }
        break;
    case 4:
        D_80141880_bossCtl.stateTimer--;
        o->posZ = -0x1B40;
        t = D_80141880_bossCtl.stateTimer;
        if (t % 10 == 0) {
            { u16 x = o->posX;
            v20.vx = x - 0xDC;
            v20.vy = o->posY - 0x240;
            v20.vz = o->posZ - 0x40;

            if (t & 8) {
                v20.vx = x + 0xDC;
            } }

            SpecterLand_Room46Boss_MissileFire_8013F5A8(&v20);
            o->recoilStep = 0x20;
            o->recoil = 0x20;
        }

        if (D_8014188C_stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(5);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0x10);
        }
        break;
    case 5:
        o->posZ = -0x1B40;

        if (o->animPlaying == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(6);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0xD);
            Sound_PlaySE_800878D0(0xB4);
        }
        break;
    case 7:
        if (o->animPlaying == 0) {
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0x12);
            SpecterLand_Room46Boss_SetState_8013EF00(8);
            D_8014188C_stateTimer = 0xF0;
        }
        break;
    case 8:
        D_80141880_bossCtl.stateTimer--;
        o->posZ = -0x1B40;

        if (D_80141880_bossCtl.stateTimer == 0xE4) {
            v28.vy = -0xA00;
            v28.vx = o->posX;
            v28.vz = o->posZ + 0x320;
            // the third argument is not read: SeekerSpawn delays each seeker by its slot index (i << 5)
            SpecterLand_Room46Boss_SeekerSpawn_8013E1D0(&v28, 1, 0);
            SpecterLand_Room46Boss_SeekerSpawn_8013E1D0(&v28, 0, 0x20);
            SpecterLand_Room46Boss_SeekerSpawn_8013E1D0(&v28, 4, 0x40);
            SpecterLand_Room46Boss_SeekerSpawn_8013E1D0(&v28, 4, 0x60);
        }

        if (D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(9);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0x13);
            Sound_PlaySE_800878D0(0xB3);
        }
        break;
    case 6:
    case 9:
        if (o->animPlaying == 0) {
            SpecterLand_Room46Boss_ToIdle_8013EE74();
        }
        break;
    case 12:
        if (D_80141880_bossCtl.farTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(1);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 3);
            o->animHold = 1;
            break;
        }

        if (--D_80141880_bossCtl.stateTimer == 0) {
            v30.vx = o->posX - 0x80;
            v30.vy = o->posY - 0xA4;
            v30.vz = o->posZ - 0x200;

            for (i = 0; i < 2; i++) {
                Effect_SpawnGlow_8006EDD8(&v30, 1, 0x400, 0);
                Effect_Spawn_80069918(0x112, &v30);
                v30.vx += 0x100;
            }

            SpecterLand_Room46Boss_SetState_8013EF00(0xD);
            o->velX = 0;
            o->velZ = 0x20;
            Camera_Shake_80048A20(1);
            D_8014188C_stateTimer = 0;
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 4);
            SpecterLand_Room46Boss_LoopSEStop_8013DF60(0xB1);
            SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB2);
            Sound_PlaySE_800878D0(0xAD);
        }

        v38.vx = o->posX - 0x80;
        v38.vy = o->posY - 0x40;
        v38.vz = o->posZ - 0x200;

        for (i = 0; i < 2; i++) {
            Effect_SpawnFrom_8006974C(0xC8, &v38, D_80141640_effectScripts, 0);
            Effect_SpawnFrom_8006974C(0xC9, &v38, D_80141640_effectScripts, 0);
            v38.vx += 0x100;
        }

        Camera_Shake_80048A20(0);
        break;
    case 13:
        D_80141880_bossCtl.stateTimer++;
        VectorNormalSS(&o->velX, &o->dir);
        v58.vx = 0;
        v58.vy = 0;
        v58.vz = -0x1000;
        v40.vx = o->posX - 0x80;
        v40.vy = o->posY - 0xA4;
        v40.vz = o->posZ - 0x200;
        v48.vx = o->posX - 0x80;
        v48.vy = o->posY - 0xA4;
        v48.vz = o->posZ - 0x5E8;
        v50.vx = o->posX - 0x100;
        v50.vy = o->posY - 0x40;
        v50.vz = o->posZ - 0x5E8;
        v48.vx -= o->velX;

        for (i = 0, pv = &v40; i < 2; i++) {
            k = 0; // dead store (k is set before its read further down); needed for the byte match
            Effect_Spawn_80069918(4, &v50);
            Effect_Spawn_80069918(5, &v50);

            if ((D_80141880_bossCtl.stateTimer & 3) == 1) {
                Effect_SpawnRings_800702E4(pv, D_80141660_jetRing, 1, 0, &v58);
            }

            Effect_DrawStrip_8006F430(pv, 2, D_80141858_jetTexture, 0x20 - D_80141880_bossCtl.stateTimer);
            v40.vx += 0x100;
            v48.vx += 0x100;
            v50.vx += 0x200;
        }

        o->posX += o->velX;
        o->posZ += o->velZ - (5 - o->hp) * 2;
        d = (D_800EC2A0_player.posX - o->posX) / 256;
        if ((s16)d >= -3) {
            if ((s16)d > 3) {
                d = 3;
            }
        } else {
            d = -3;
        }

        { s32 w = (u16)o->velX; o->velX = d + w; }

        if (o->posZ >= -0x127F) {
            o->velZ -= 2;
        } else {
            o->velZ += 4;
        }

        if (o->posZ >= -0xE7F) {
            o->posZ = -0xE80;
            Camera_Shake_80048A20(1);
            SpecterLand_Room46Boss_SetState_8013EF00(0xE);
            D_8014188C_stateTimer = 0x28;
            v60.vx = o->posX;
            v60.vy = o->posY - 0x80;
            v60.vz = o->posZ + 0x200;
            SpecterLand_Room46Boss_DebrisBurst_8013D8E4(&v60);
            Effect_SpawnRings_800702E4(&v60, D_801416B4_crashRing, 1, 0, &o->dir);
            { s32 i;

            for (i = 0x10; i > 0; i--) {
                Effect_SpawnFrom_8006974C(0xCD, &v60, D_80141640_effectScripts, 0);
            }
            }

            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 2);
            o->dir.vx = 0;
            o->dir.vy = 0;
            o->dir.vz = 0x1000;
            SpecterLand_Room46Boss_LoopSEStop_8013DF60(0xB2);
            SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB1);
            Sound_PlaySE_800878D0(0xAE);
            Sound_PlaySE_800878D0(0x4D);
        }

        D_80142730_chargeHitPoint.x = o->posX;
        D_80142730_chargeHitPoint.y = o->posY + 0x100;
        D_80142730_chargeHitPoint.z = o->posZ + 0x200;
        SpecterLand_AddHitSphere_8013D890(&D_80142730_chargeHitPoint, o, 0x200, 0x200);
        break;
    case 14:
        if (--D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(0x10);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 3);
            o->animHold = 1;
            D_80141880_bossCtl.stateTimer = 0x1E;
        }
        break;
    case 16:
        if (--D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_LoopSEStop_8013DF60(0xB1);
            SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB2);
            SpecterLand_Room46Boss_SetState_8013EF00(0x11);

            if (o->posX > 0x600) {
                o->spin = 0x2D;
                SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 6);
            } else {
                o->spin = -0x2D;
                SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 5);
            }

            o->animHold = 1;
            D_8014188C_stateTimer = 0x16;
            o->speed = 0x10;
            o->savedSpin = o->spin;
            Sound_PlaySE_800878D0(0xAF);
        }
        break;
    case 17:
        if (o->animPlaying == 0) {
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, o->animIdx + 2);
        }

        if (--D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(0x12);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, o->animIdx + 2);
            o->animHold = 1;
            D_80141880_bossCtl.stateTimer = 0xF;
            SpecterLand_Room46Boss_LoopSEStop_8013DF60(0xB2);
            SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB1);
        }

        o->posX -= (o->dir.vx * o->speed) >> 12;
        o->posZ -= (o->dir.vz * o->speed) >> 12;

        if (o->speed < 0x40) {
            o->speed += 4;
        }

        v68.vx = o->posX + o->dir.vx / 8 + (((u16)RND() >> 8) - 0x80) * 2;
        v68.vy = o->posY - 0x20;
        v68.vz = o->posZ + o->dir.vz / 8 + (((u16)RND() >> 8) - 0x80) * 2;
        Effect_Spawn_80069918(6, &v68);
        break;
    case 18:
        o->spin = 0;

        if (--D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(0x13);
            D_80141880_bossCtl.stateTimer = 0x16;
            o->speed = 0x10;

            if (o->posX < 0x600) {
                SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 5);
            } else {
                SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 6);
            }

            o->animHold = 1;
            o->spin = o->savedSpin;
            SpecterLand_Room46Boss_LoopSEStop_8013DF60(0xB1);
            SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB2);
        }
        break;
    case 19:
        if (--D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(0x14);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 4);
            o->velX = (0x600 - o->posX) / 32;
            o->velZ = -0x20;
            o->spin = 0;
        }

        o->posX += (o->dir.vx * o->speed) >> 12;
        o->posZ += (o->dir.vz * o->speed) >> 12;

        if (o->speed < 0x40) {
            o->speed += 4;
        }
        break;
    case 20:
        o->posX += o->velX;
        o->posZ += o->velZ;
        if (o->posZ < -0x15D8) {
            for (i = 0; i < 4; i++) {
                v70.vx = o->posX + (((u16)RND() >> 8) - 0x80) * 4;
                v70.vy = o->posY - 0x80;
                v70.vz = o->posZ;
                Effect_Spawn_80069918(6, &v70);
            }

            o->spin = 0x44;
            o->velZ += 3;
            Camera_Shake_80048A20(0);

            if (o->animIdx != 0) {
                Sound_PlaySE_800878D0(0xAF);
            }

            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0);
        } else {
            o->velZ -= 0xA;
        }

        if (o->posZ < -0x1CB0) {
            o->velZ = 0;
            o->velX = 0;
            SpecterLand_Room46Boss_SetState_8013EF00(0x15);
            o->spin = 0;
            v78.vx = o->posX;
            v78.vy = o->posY - 0x60;
            v78.vz = o->posZ;
            Effect_SpawnRings_800702E4(&v78, D_801416B4_crashRing, 1, 0, 0);
            Sound_PlaySE_800878D0(0xAF);
        }
        break;
    case 21:
        o->posX += o->velX;
        o->posZ += o->velZ;
        o->velZ++;

        if (o->posZ >= -0x1B3F) {
            D_80141880_bossCtl.stateTimer = 0x3C;
            o->posZ = -0x1B40;
            o->spin = 0;
            SpecterLand_Room46Boss_ToIdle_8013EE74();
            D_80141880_bossCtl.attacks = 0;
            SpecterLand_Room46Boss_LoopSEStop_8013DF60(0xB2);
            SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB1);
        }

        o->posX += (s16)o->dir.vx >> 8;
        o->posZ += (s16)o->dir.vz >> 8;
        break;
    case 24:
        o->posX += o->velX;
        o->velX = o->velX * 3 / 4;
        if (o->velX != 0) {
            Camera_Shake_80048A20(1);
        }

        if (--D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(0x10);
            D_80141880_bossCtl.stateTimer = 0x14;
            SpecterLand_Room46Boss_LoopSEStop_8013DF60(0xB1);
        }
        break;
    case 25:
        if (--D_80141880_bossCtl.stateTimer == 0) {
            D_800E6A7E_zako0Status = 1;
            o->active = 0;
        }

        if (D_80141880_bossCtl.stateTimer == 0x76) {
            Effect_Explosion_8006B450(o->posX, o->posY, o->posZ);
            Sound_PlaySE_800878D0(0xB0);
        }

        if (D_80141880_bossCtl.stateTimer == 0x5A) {
            memset(&v88, 0, 8);
            v88.vx = o->posX;
            v88.vy = o->posY - 0x100;
            v88.vz = o->posZ;
            v80 = v88;
            Effect_Spawn_80069918(0x112, &v80);
            SpecterLand_Room46Boss_FlungDriverLaunch_8013EC94(o->posX, o->posY - 0x100, o->posZ);
            Effect_GroundImpact_8006B5D0(o->posX, o->posY - 0x100, o->posZ);
            Sound_PlaySE_800878D0(0xA8);
            Sound_PlaySE_800878D0(0x6E);
        }

        if (D_80141880_bossCtl.stateTimer == 0x62) {
            Sound_PlaySE_800878D0(0x94);
            Sound_PlaySE_800878D0(0x95);
        }

        if ((u32)(D_80141880_bossCtl.stateTimer - 0x44) < 5) {
            SpecterLand_ScreenFlash_8013F954(0xE6F0FF);
            D_80141880_bossCtl.bodyGone = 1;
            D_80141880_bossCtl.flash = 0xDC;
        }

        if (D_80141880_bossCtl.stateTimer == 0x50) {
            memset(&v90, 0, 8);
            v90.vy = -0xA00;
            v90.vx = o->posX;
            v90.vz = o->posZ;
            v88 = v90;

            for (i = 0; i < 0x18; i++) {
                Effect_SpawnFrom_8006974C(0xCF, &v88, D_80141640_effectScripts, 0);
            }

            SpecterLand_Room46Boss_LoopSEStop_8013DF60(0xB1);
            Sound_PlaySE_800878D0(0xB0);
        }

        if (D_80141880_bossCtl.stateTimer < 0x48) {
            u8 e = D_80141880_bossCtl.flash;
            if (e != 0) {
                SpecterLand_ScreenFlash_8013F954(((e >> 2) << 16) | ((e >> 1) << 8) | e);
                D_80141880_bossCtl.flash -= 4;
            }
        }

        if (D_8014188C_stateTimer == 0x48) {
            memset(&v98, 0, 8);
            v98.vy = -0xA00;
            v98.vx = o->posX;
            v98.vz = o->posZ;
            v90 = v98;

            for (i = 0; i < 0x1E; i++) {
                Effect_SpawnFrom_8006974C(0xCF, &v90, D_80141640_effectScripts, 0);
            }

            SpecterLand_Room46Boss_DebrisBurst_8013D8E4(&v90);
            Effect_SpawnGlow_8006EDD8(&v90, 0, 0x800, 5);
            Effect_SpawnGlow_8006EDD8(&v90, 0, 0x52C, 8);
            Effect_SpawnRings_800702E4(&v90, D_80141804_deathRings, 3, 0, 0);
            v90.vy = -0xA40;
            Effect_SpawnRings_800702E4(&v90, D_80141804_deathRings - 0x54, 1, 6, 0); // the 0x54-byte template before deathRings
            v90.vy = -0xBA4;
            Effect_SpawnRings_800702E4(&v90, D_80141804_deathRings - 0x54, 1, 0xD, 0);
            v90.vy = -0xD20;
            Effect_SpawnRings_800702E4(&v90, D_80141804_deathRings - 0x54, 1, 0x16, 0);
            Sound_PlaySE_800878D0(0x6C);
            Sound_PlaySE_800878D0(0x82);
            Collision_Remove_80072078(&o->posX);
            Collision_Remove_80072078(&D_8014231C_weakPointShape);
        }

        if ((u32)(D_80141880_bossCtl.stateTimer - 0x2F) < 0x15) {
            if ((D_80141880_bossCtl.stateTimer & 7) == 0) {
                Sound_PlaySE_800878D0(0x6C);
            }

            if ((D_80141880_bossCtl.stateTimer & 7) == 3) {
                Sound_PlaySE_800878D0(0x95);
            }
        }

        if (D_8014188C_stateTimer >= 0x1F) {
            Camera_Shake_80048A20(2);
            SpecterLand_Room46Boss_RumbleHigh_8013DE6C();
        } else {
            Camera_Shake_80048A20(0);
            SpecterLand_Room46Boss_RumbleLow_8013DE44();
        }
        break;
    }

    {
    s32 w;

    if (o->posX < 0x80) {
        w = 0x80;
    } else if (o->posX > 0xB80) {
        w = 0xB80;
    } else {
        w = o->posX;
    }

    o->posX = w;
    }

    if ((u32)(D_80141881_bossState - 0xE) < 3 || (u32)(o->hp - 1) < 3) {
        for (i = 2; i >= 0; i--) {
            v80.vx = o->posX + (((u16)RND() >> 8) - 0x80) * 2;
            v80.vy = o->posY - (((RND() >> 8) & 0x7F) + 0x80);
            v80.vz = o->posZ + (((u16)RND() >> 8) - 0x80) * 2;

            if (i == 0 && o->hp < 3) {
                Effect_SpawnPuff_8006D5A8(&v80);
            } else {
                Effect_Spawn_80069918(7, &v80);
            }
        }
    }

    if (D_80141880_bossCtl.state == 0x19) {
        if (D_80141880_bossCtl.bodyGone == 0) {
            SpecterLand_Room46Boss_Draw_8013EFCC(o);
        }
    } else {
        SpecterLand_Room46Boss_StepAnim_8013EF44(o);
        Matrix_Identity_8004639C(&mA0);
        RotMatrixY(o->spin, &mA0);
        ApplyMatrixSV(&mA0, &o->dir, &o->dir);
        VectorNormalSS(&o->dir, &o->dir);
        SpecterLand_Room46Boss_Draw_8013EFCC(o);
        D_801422F8_weakPoint.posX = o->posX;
        D_801422F8_weakPoint.posY = o->posY - 0x80;
        D_801422F8_weakPoint.posZ = o->posZ - 0x200;

        if (o->weakHitCooldown != 0) {
            o->weakHitCooldown--;
        }

        if (o->bodyHitCooldown != 0) {
            o->bodyHitCooldown--;
        }
    }

    if (D_80141880_bossCtl.state != 0x19) {
        q = &D_801422F8_weakPoint;
        if ((q->contact >> 28) == 0xB && o->weakHitCooldown == 0) {
            {
            Hit *hh;
            hh = Collision_GetShape_800721D0((u16)o->contact & 0xFFF);
            v88.vx = q->posX;
            v88.vy = q->posY - 0x80;
            v88.vz = q->posZ - 0x80;

            if ((D_80141880_bossCtl.state == 0xE || D_80141880_bossCtl.state == 0x10) && (hh->unk24 & 0xFF00) != 0xD00 && (hh->unk24 & 0xFF00) != 0xF00) {
                SpecterLand_Room46Boss_DebrisBurst_8013D8E4(&v88);
                Camera_Shake_80048A20(0);
                Effect_Spawn_80069918(0x102, &v88);
                Effect_SpawnGlow_8006EDD8(&v88, 0, 0x300, 0);
                SpecterLand_Room46Boss_SetState_8013EF00(0x18);
                SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 3);
                o->animHold = 1;
                D_80141880_bossCtl.stateTimer = 0x14;

                if (o->posX > D_800EC2C4_playerPosX) {
                    o->velX = 0x80;
                } else {
                    o->velX = -0x80;
                }

                Sound_PlaySE_800878D0(0x4D);
                Sound_PlaySE_800878D0(0x82);

                if (--o->hp == 0) {
                    SpecterLand_Room46Boss_SeekersClear_8013E1AC();
                    SpecterLand_Room46Boss_SetState_8013EF00(0x19);
                    D_8014188C_stateTimer = 0x82;
                    Player_SetMode_8007B3D4(0xE);
                }
            } else {
                Effect_Spawn_80069918(0x117, &v88);
                Camera_Shake_80048A20(0);
                Sound_PlaySE_800878D0(0x60);
            }
            }

            SpecterLand_Room46Boss_RumbleHit_8013DE1C();
            o->weakHitCooldown = 0x10;
        }

        if (D_80141880_bossCtl.state != 0x19 && (o->contact >> 28) == 0xB && (*(u32 *)&o->recoil & 0xFFFF0000) == 0
            && D_80141880_bossCtl.state != 0xE && D_80141880_bossCtl.state != 0x18) {
            h = Collision_GetShape_800721D0((u16)o->contact & 0xFFF);
            k = Collision_GetType_80072214((u16)o->contact & 0xFFF);
            v90.vy = -0xA00;
            v90.vx = o->posX;
            v90.vz = o->posZ;
            Effect_SpawnRings_800702E4(&v90, D_8014175C_hitRing, 1, 0, 0);

            if ((h->unk24 & 0xFF00) != 0xD00 && (h->unk24 & 0xFF00) != 0xE00 && (h->unk24 & 0xFF00) != 0xF00 && k != 2) {
                v98.vy = 0;
                v98.vx = D_800EC2A0_player.posX - o->posX;
                v98.vz = D_800EC2A0_player.posZ - o->posZ;
                VectorNormalSS(&v98, &v98);
                D_80141880_bossCtl.pushTime = 0x14;
                D_80141880_bossCtl.pushX = v98.vx / 32;
                D_80141880_bossCtl.pushY = 0;
                D_80141880_bossCtl.pushZ = v98.vz / 32;
                Effect_Spawn_80069918(0x112, D_800B4E48_playerBodyPoint);
            }

            Camera_Shake_80048A20(0);
            Sound_PlaySE_800878D0(0x82);
            Sound_PlaySE_800878D0(0x4B);
            SpecterLand_Room46Boss_RumbleHit_8013DE1C();
            o->bodyHitCooldown = 0x10;
        }
    }

    SpecterLand_Room46Boss_DebrisUpdate_8013DA4C();
    SpecterLand_Room46Boss_FlungDriverUpdate_8013ECD4();

    if (D_80141881_bossState != 0x19) {
        SpecterLand_Room46Boss_MissilesUpdate_8013F6F8();
        SpecterLand_Room46Boss_SeekersUpdate_8013E2BC();
        SpecterLand_Room46Boss_PushSpike_8013F0E0();
    }
}
