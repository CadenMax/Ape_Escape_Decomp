#include "ctx.h"
#include "player.h"
#include "tvtowerboss.h"

typedef struct {
    u8 pad[0x24];
    s16 unk24;
} Hit;

extern TVBossActor D_80143D70_bossActors;
extern TVBossCtl D_80143EF8_bossCtl;
extern u8 D_80143F04_waitingFlag;
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern s16 D_800E6A7E_zako0Status;
extern SVECTOR D_80143AC4_divePoints[];
extern u8 D_80143850_frontRing[];
extern u8 D_80143754_shakeRing[];
extern u8 D_801437A8_explodeRings[];
extern u8 D_8014394C_chargeRings[];
extern u8 D_801438F8_groundWaveRing[];
extern u8 D_80143718_effectScripts[];

extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern Hit *Collision_GetShape_800721D0(s32);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void TVTower_SpawnDebris_8013D554(SVECTOR *);
extern void Camera_Shake_80048A20(s32);
extern void *memset(void *, s32, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, SVECTOR *);
extern void TVTower_VibrateHit_8013DA8C(void);
extern void Sound_PlaySE_800878D0(s32);
extern void TVTower_SpawnStreaks8_8013DE24(SVECTOR *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void TVTower_LoopSEBStop_8013DC38(s32);
extern void TVTower_Boss_StartTakeoff_8014097C(TVBossActor *);
extern void TVTower_Boss_ClearBomb_8013F190(void);
extern void Player_SetMode_8007B3D4(s32);
extern void Camera_EndSlingshotAim_8004B530(void);
extern void TVTower_Boss_StepToTarget_801407FC(TVBossActor *, s32, s32, s32);
extern s32 TVTower_Boss_NearTarget_80140794(TVBossActor *, s32);
extern void TVTower_ScreenTint_8013E464(u32);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void TVTower_LoopSEAStart_8013DBA8(s32);
extern void Collision_Remove_80072078(void *);
extern void TVTower_LoopSEAStop_8013DBD0(s32);
extern void TVTower_VibrateWeak_8013DAB4(void);
extern void TVTower_VibrateStrong_8013DADC(void);
extern void TVTower_SetActorAnim_80140948(TVBossActor *, s32);
extern void TVTower_Boss_PushBack_80140BF0(TVBossActor *, s32, s32);
extern void TVTower_Boss_RingEffects_80140A90(TVBossActor *);
extern void TVTower_Boss_StartChargeEffect_8013E53C(SVECTOR *, s32);
extern void TVTower_Boss_LaunchDrones_8013F6EC(SVECTOR *);
extern void TVTower_Boss_StartGroundWaves_8013ED18(SVECTOR *);
extern s32 rsin(s32);
extern s32 rcos(s32);
extern void TVTower_Boss_StartRetreat_80140A18(TVBossActor *);
extern u32 SquareRoot0(s32);
extern void TVTower_Boss_DropBomb_8013F1B4(SVECTOR *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern void TVTower_Boss_Draw_8013EBC8(void);
extern void TVTower_Boss_LaunchMissile_8013DE7C(SVECTOR *);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void TVTower_Boss_UpdateMissiles_8013DF68(TVBossActor *);
extern void TVTower_UpdateDebris_8013D6BC(void);
extern void TVTower_Boss_UpdateChargeEffect_8013E6E4(void);
extern void TVTower_Boss_UpdateDrones_8013F8B8(void);
extern void TVTower_Boss_UpdateBomb_8013F240(void);
extern void TVTower_Boss_UpdateGroundWaves_8013EE1C(TVBossActor *);

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// Room 0x44 boss: a flying boss with 6 hp. While landed (state 2) it charges twice, each charge launching drones or ground waves at random; then it takes off and orbits, firing missiles or diving at Spike and dropping a bomb at the bottom of the dive (y -0x1258), then retreats to the far end and lands. Its death sets D_800E6A7E_zako0Status = 1, which the room mechanism turns into cutscene 1 and Game_Transition(0x12) (stage clear).
void TVTower_Boss_Update_80140D60(void) {
    SVECTOR v18;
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
    TVBossActor *o;
    SVECTOR *sc;
    Hit *h;
    TVBossCtl *e;
    Player *pl;
    SVECTOR *tp;
    MATRIX *m;
    u16 f;
    s32 i;
    s32 best;
    u32 bestd;
    u32 d;
    s32 t;
    s32 a;
    s32 kk;
    s32 tb;
    s32 tc;
    s32 u;

    sc = (SVECTOR *)0x1F800000;
    o = &D_80143D70_bossActors;
    if (o->dead == 1) {
        return;
    }

    f = o->animFrame;
    o->animFrame = f + 1;
    if (o->anims[o->animIdx].end < o->animFrame) {
        o->animFrame = f;
        o->animPlaying = 0;
    }

    sc[0].vy = 0;
    sc[0].vx = D_800EC2A0_player.posX - o->posX;
    sc[0].vz = D_800EC2A0_player.posZ - o->posZ;
    VectorNormalSS((SVECTOR *)0x1F800000, (SVECTOR *)0x1F800000);
    sc[1].vy = 0;
    sc[1].vx = o->target.vx - o->posX;
    sc[1].vz = o->target.vz - o->posZ;
    VectorNormalSS((SVECTOR *)0x1F800008, (SVECTOR *)0x1F800008);
    sc[2].vx = 0;
    sc[2].vz = 0;
    sc[2].vy = o->target.vy - o->posY;
    VectorNormalSS((SVECTOR *)0x1F800010, (SVECTOR *)0x1F800010);

    if (o->hp != 0 && (o->contact >> 28) == 0xB && o->state < 0x14 && o->hitCooldown == 0) {
        h = Collision_GetShape_800721D0(*(u16 *)&o->contact & 0xFFF);
        v18.vx = o->posX + o->dir.vx / 4;
        v18.vy = 0;
        v18.vz = o->posZ + o->dir.vz / 4;

        if ((o->animIdx == 1 || o->animIdx == 8 || o->animIdx == 3 || o->animIdx == 6)
            && (h->unk24 & 0xFF00) != 0xD00 && (h->unk24 & 0xFF00) != 0xF00) {
            if (o->posY >= -0x11FF) {
                v18.vy = o->posY - 0x200;
            } else {
                v18.vy = o->posY;
            }

            Effect_Explosion_8006B450(v18.vx, v18.vy, v18.vz);
            TVTower_SpawnDebris_8013D554(&v18);
            Camera_Shake_80048A20(1);
            memset(&v28, 0, 8);
            v28.vx = D_800EC2A0_player.dir.vx;
            v28.vz = D_800EC2A0_player.dir.vz;
            v20 = v28;
            Effect_SpawnRings_800702E4(&v18, D_80143850_frontRing, 1, 0, &v20);
            v18.vy = 0;
            v18.vx = D_800EC2A0_player.posX - o->posX;
            v18.vz = D_800EC2A0_player.posZ - o->posZ;
            VectorNormalSS(&v18, &v18);
            o->velX = -v18.vx / 16;
            o->velY = 0;
            o->velZ = -v18.vz / 16;
            o->state = 0x14;
            o->hitCooldown = 0x18;
            o->timer = 0x18;
            o->missiles = 0;
            o->hp--;
            TVTower_VibrateHit_8013DA8C();
            Sound_PlaySE_800878D0(0x95);
            Sound_PlaySE_800878D0(0x4D);
            Sound_PlaySE_800878D0(0x78);
        } else {
            o->hitCooldown = 0xC;
            v18.vy = o->posY - 0x100;
            TVTower_SpawnStreaks8_8013DE24(&v18);
            TVTower_SpawnStreaks8_8013DE24(&v18);
            Camera_Shake_80048A20(0);
            Sound_PlaySE_800878D0(0x22);
            Sound_PlaySE_800878D0(0x60);
            TVTower_VibrateHit_8013DA8C();
        }
    }

    switch (o->state) {
    case 20:
        o->posX += o->velX;
        o->posY -= 8;
        o->posZ += o->velZ;
        o->velX = o->velX * 3 / 4;
        o->velZ = o->velZ * 3 / 4;
        o->effectC8Frames = 0x7530;
        o->roll = (o->roll + 0x1022) % 0x1000;
        o->pitch = (o->pitch + 0xFF5) % 0x1000;
        memset(&v20, 0, 8);
        v20.vx = o->posX + o->dir.vx / 4;
        v20.vy = o->posY - 0x80;
        v20.vz = o->posZ + o->dir.vz / 4;
        v18 = v20;
        Effect_Spawn_80069918(7, &v18);
        Effect_Spawn_80069918(5, &v18);

        if (--o->timer == 0) {
            TVTower_LoopSEBStop_8013DC38(0xBB);
            TVTower_Boss_StartTakeoff_8014097C(o);
            Sound_PlaySE_800878D0(0xBA);

            if (o->hp == 0) {
                o->state = 0x15;
                o->target.vy = -0x1680;
                o->target.vx = 0;
                o->target.vz = 0x400;
                o->lookAt = o->target;
                TVTower_Boss_ClearBomb_8013F190();
                Player_SetMode_8007B3D4(0xE);
            }
        }
        break;
    case 21:
        Camera_EndSlingshotAim_8004B530();
        TVTower_Boss_StepToTarget_801407FC(o, 0x18, 0x18, 0x18);
        { s32 k = ((RND() >> 8) & 7) + 0x1000; o->pitch = (o->pitch + k - 3) % 0x1000; }
        { s32 k = ((RND() >> 8) & 7) + 0x1000; o->roll = (o->roll + k - 3) % 0x1000; }

        if (TVTower_Boss_NearTarget_80140794(o, 0x40)) {
            o->state = 0x16;
            o->lookAt.vy = -0x1000;
            o->velY = -0xA;
            o->timer = 2;
            o->spinOrTint = 0x38;
        }

        if (((RND() >> 8) & 7) == 0) {
            o->effectC8Frames = 4;
        }

        if (((RND() >> 8) & 0xF) == 0) {
            Sound_PlaySE_800878D0(0x4B);
        }

        if (((RND() >> 8) & 7) == 0) {
            Sound_PlaySE_800878D0(0x4D);
        }
        break;
    case 22:
        Camera_EndSlingshotAim_8004B530();
        { s32 k = o->spinOrTint + 0x1000; o->pitch = (o->pitch + k) % 0x1000; }
        { s32 k = o->spinOrTint + 0x1000; o->roll = (o->roll + k) % 0x1000; }
        o->posY += o->velY;
        o->velY += 0x28;

        if (o->posY >= -0xFFF) {
            o->posY = -0x1000;
            o->spinOrTint = -o->spinOrTint;
            o->velY = -o->velY / 3;

            if (--o->timer == 0) {
                o->state = 0x17;
                o->timer = 0xB4;
                Sound_PlaySE_800878D0(0x78);
            } else {
                memset(&v28, 0, 8);
                v28.vy = -0x1010;
                v28.vx = o->posX;
                v28.vz = o->posZ;
                v20 = v28;
                Effect_SpawnRings_800702E4(&v20, D_80143754_shakeRing, 1, 0, 0);
                Sound_PlaySE_800878D0(0x4D);
            }

            Camera_Shake_80048A20(1);
        }
        break;
    case 23:
        Camera_EndSlingshotAim_8004B530();

        if (--o->timer == 0) {
            o->dead = 1;
            break;
        }

        if ((u16)(o->timer - 0xAF) < 4) {
            TVTower_ScreenTint_8013E464(0xE6F0FF);
            o->spinOrTint = 0xA0;
            o->hidden = 1;
            Sound_PlaySE_800878D0(0xBD);
            Sound_PlaySE_800878D0(0x79);
        }

        if (o->timer < 0xAE && o->spinOrTint != 0) {
            { u8 a8 = o->spinOrTint; TVTower_ScreenTint_8013E464(((a8 >> 2) << 16) | ((a8 >> 1) << 8) | a8); }
            o->spinOrTint--;
        }

        if (o->timer == 0xAF) {
            memset(&v30, 0, 8);
            v30.vy = -0xF00;
            v30.vx = o->posX;
            v30.vz = o->posZ;
            v28 = v30;
            TVTower_SpawnDebris_8013D554(&v28);
            Effect_SpawnGlow_8006EDD8(&v28, 0, 0xBB8, 5);
            Effect_SpawnRings_800702E4(&v28, D_801437A8_explodeRings, 3, 0, 0);
            v28.vy = -0x1040;
            Effect_SpawnRings_800702E4(&v28, D_801437A8_explodeRings + 0x54, 1, 6, 0);
            v28.vy = -0x129E;
            Effect_SpawnRings_800702E4(&v28, D_801437A8_explodeRings + 0x54, 1, 0xD, 0);
            v28.vy = -0x13E8;
            Effect_SpawnRings_800702E4(&v28, D_801437A8_explodeRings + 0x54, 1, 0x16, 0);
            { s32 k; for (k = 0x14; k >= 0; k--) {
                v28.vx = o->posX + (((u16)RND() >> 8) - 0x80) * 4;
                { s32 dy = (RND() >> 6) & 0x3FC; v28.vy = -0x1000 - dy; }
                v28.vz = o->posZ + (((u16)RND() >> 8) - 0x80) * 4;
                Effect_Spawn_80069918(6, &v28);
            } }

            TVTower_LoopSEAStart_8013DBA8(0xBC);
            Sound_PlaySE_800878D0(0x79);
            Collision_Remove_80072078(&o->posX);
        }

        if (o->timer == 0x8C) {
            TVTower_LoopSEAStop_8013DBD0(0xBC);
        }

        if (o->timer >= 0x69) {
            if ((o->timer & 7) == 0) {
                Sound_PlaySE_800878D0(0x79);
            }

            if ((o->timer & 0xF) == 0) {
                Sound_PlaySE_800878D0(0x80);
            }
        }

        if (o->timer < 0x50) {
            Camera_Shake_80048A20(0);
        } else if (o->timer < 0x78) {
            Camera_Shake_80048A20(1);
            TVTower_VibrateWeak_8013DAB4();
        } else {
            Camera_Shake_80048A20(2);
            TVTower_VibrateStrong_8013DADC();
        }

        if (o->timer > 0x50) {
            memset(&v38, 0, 8);
            v38.vx = o->posX + (((u16)RND() >> 8) - 0x80) * 8;
            v38.vy = -0x1000 - ((u16)RND() >> 8) * 3;
            v38.vz = o->posZ + (((u16)RND() >> 8) - 0x80) * 8;
            v30 = v38;
            Effect_Spawn_80069918(7, &v30);
        }

        if (o->timer > 0x78) {
            memset(&v40, 0, 8);
            v40.vx = o->posX + (((u16)RND() >> 8) - 0x80) * 4;
            { s32 dy = (RND() >> 7) & 0x1FE; v40.vy = -0x1000 - dy; }
            v40.vz = o->posZ + (((u16)RND() >> 8) - 0x80) * 4;
            v38 = v40;
            Effect_Spawn_80069918(7, &v38);
        }

        if (o->timer == 0x96) {
            { s32 k; for (k = 0x14; k >= 0; k--) {
                v40.vx = o->posX;
                { s32 dy = (RND() >> 6) & 0x3FC; v40.vy = -0x1000 - dy; }
                v40.vz = o->posZ;
                Effect_Spawn_80069918(5, &v40);
            } }
        }

        if (o->timer == 0x1E) {
            D_800E6A7E_zako0Status = 1;
        }
        break;
    case 0:
        o->posX = 0;
        kk = -0x1000;
        o->posY = kk;
        o->posZ = 0x1400;
        o->target.vz = 0x400;
        o->target.vx = 0;
        o->target.vy = kk;
        o->lookAt = o->target;
        o->turnRate = 0x22;

        if (D_80143EF8_bossCtl.waiting != 0) {
            break;
        }

        if (o->animPlaying == 0 && o->animIdx != 2) {
            TVTower_SetActorAnim_80140948(o, 2);
            Sound_PlaySE_800878D0(0x4D);
            Sound_PlaySE_800878D0(0x60);
            Camera_Shake_80048A20(1);
        }

        if (--o->timer == 0) {
            o->state = 2;
            D_80143EF8_bossCtl.timer = 0x14;
            D_80143EF8_bossCtl.charges = 2;
        }

        TVTower_Boss_PushBack_80140BF0(o, 3, 1);
        break;
    case 2:
        {
            TVBossCtl *e1 = &D_80143EF8_bossCtl;
            if (e1->charges == 0 && e1->timer == 0) {
                o->state = 3;
                o->timer = o->hp * 30 + 0x48;
                TVTower_SetActorAnim_80140948(o, 6);
                TVTower_Boss_RingEffects_80140A90(o);
                e1->timer = 0x3F;
                TVTower_LoopSEAStop_8013DBD0(0xBE);
            }

            if (e1->timer != 0) {
                D_80143EF8_bossCtl.timer--;
            }
        }

        {
            TVBossCtl *e2 = &D_80143EF8_bossCtl;
            if (e2->charges != 0 && e2->timer == 0) {
                e2->charges--;
                e2->chargeDelay = 0x1E;
                v48.vx = o->posX + o->dir.vx / 3;
                v48.vy = o->posY - 0x380;
                { u16 r = D_800AE9D0_rand1 * 5 + 1; e2->attack = (r >> 8) & 1; D_800AE9D0_rand1 = r; }
                e2->timer = 0x12C;
                e2->itemDropped = 0;
                v48.vz = o->posZ + o->dir.vz / 3;
                TVTower_Boss_StartChargeEffect_8013E53C(&v48, e2->attack);
                Sound_PlaySE_800878D0(0x8E);
                Sound_PlaySE_800878D0(0x80);
                Effect_SpawnRings_800702E4(&v48, D_8014394C_chargeRings + e2->attack * 0x54, 3, 6, &o->dir);
            }
        }

        {
            TVBossCtl *e3 = &D_80143EF8_bossCtl;
            if (e3->chargeDelay != 0) {
                e3->chargeDelay--;
                e3->timer++;

                if (e3->chargeDelay == 0) {
                    v50.vx = o->posX + o->dir.vx / 3;
                    v50.vy = o->posY - 0x380;
                    v50.vz = o->posZ + o->dir.vz / 3;

                    if (e3->attack == 0) {
                        e3->timer = 0x12C;
                        TVTower_Boss_LaunchDrones_8013F6EC(&v50);
                    } else {
                        e3->timer = 0x78;
                        TVTower_Boss_StartGroundWaves_8013ED18(&v50);
                        Effect_SpawnRings_800702E4(&v50, D_801438F8_groundWaveRing, 2, 3, &o->dir);
                        Effect_Spawn_80069918(0x113, &v50);
                    }
                }
            }
        }

        TVTower_Boss_PushBack_80140BF0(o, 3, 1);
        break;
    case 3:
        if (--o->timer == 0) {
            o->state = 4;
            TVTower_SetActorAnim_80140948(o, 7);
            Sound_PlaySE_800878D0(0x27);
            Sound_PlaySE_800878D0(0x28);
        }

        e = &D_80143EF8_bossCtl;
        if (e->timer != 0) {
            e->timer--;
            TVTower_Boss_PushBack_80140BF0(o, e->timer >> 4, 1);
        }
        break;
    case 4:
        if (o->animPlaying == 0) {
            TVTower_Boss_StartTakeoff_8014097C(o);
        }
        break;
    case 8:
        Camera_Shake_80048A20(0);

        if (o->timer != 0 && --o->timer == 0) {
            o->effectC8Frames = 0x7530;
            o->frameCount = 0;
            TVTower_LoopSEAStart_8013DBA8(0xBE);
            Sound_PlaySE_800878D0(0x4D);
        }

        if (o->animPlaying != 0) {
            break;
        }

        o->lookAt.vy = o->target.vy;

        if ((u32)o->frameCount < 0x2A) {
            TVTower_Boss_StepToTarget_801407FC(o, 5, 5, 5);
            o->posY += o->velY;

            if (++o->velY < 0) {
                o->velY = 0;
            }
        } else {
            TVTower_Boss_StepToTarget_801407FC(o, 0x30, 0x40, 0x30);
        }

        if (o->frameCount == 0x2F) {
            memset(&v58, 0, 8);
            v58.vx = o->posX;
            v58.vy = o->posY + 0x100;
            v58.vz = o->posZ;
            v50 = v58;
            Effect_SpawnRings_800702E4(&v50, D_80143754_shakeRing, 1, 0, 0);
            Camera_Shake_80048A20(1);
            Sound_PlaySE_800878D0(0x80);
            Sound_PlaySE_800878D0(0x79);
        }

        if (TVTower_Boss_NearTarget_80140794(o, 0x40)) {
            o->state = 9;
            o->turnRate = 0x38;
            o->orbitStep = 0x16;

            if ((RND() >> 8) & 1) {
                o->orbitStep = -0x16;
            }

            o->turning = 1;
            o->effectC8Frames = 0;
            o->frameCount = 0;
            o->lookAt.vx = o->posX - o->orbitStep;
            o->lookAt.vz = o->posZ;
            o->timer = ((u16)RND() >> 9) + 0x12C;
            TVTower_LoopSEAStop_8013DBD0(0xBE);
            Sound_PlaySE_800878D0(0xBA);
        }
        break;
    case 9:
        TVTower_SetActorAnim_80140948(o, 0);

        if (o->turning != 0) {
            break;
        }

        if (o->orbitAngle == 0x400) {
            o->effectC8Frames = 8;
        }

        if (o->orbitStep > 0) {
            o->dir.vx = -rsin(o->orbitAngle);
            o->dir.vz = rcos(o->orbitAngle);
        } else {
            o->dir.vx = rsin(o->orbitAngle);
            o->dir.vz = -rcos(o->orbitAngle);
        }

        o->dir.vy = 0;
        o->posX = (rcos(o->orbitAngle) * o->orbitRadius) >> 12;
        o->posZ = ((rsin(o->orbitAngle) * o->orbitRadius) >> 12) + 0x400;
        o->posY = -0x1480;
        o->orbitAngle = (o->orbitAngle + o->orbitStep + 0x1000) % 0x1000;
        o->orbitRadius = (u32)(o->orbitRadius * 31 + 0x578) >> 5;

        if (--o->timer == 0) {
            TVTower_Boss_StartRetreat_80140A18(o);
            break;
        }

        if ((u32)o->frameCount < 0x47 || o->timer < 0x47 || o->timer % 63 != 0) {
            break;
        }

        if (o->hp >= 5 || (o->hp >= 3 && ((RND() >> 8) & 7) >= 5)) {
            o->missiles = 3;
            Sound_PlaySE_800878D0(0xA8);
            Sound_PlaySE_800878D0(0x80);
        } else {
            best = 2;
            bestd = 0x4000;

            for (i = 4; i >= 0; i--) {
                tp = &D_80143AC4_divePoints[i];
                d = SquareRoot0((o->posX - tp->vx) * (o->posX - tp->vx) + (o->posZ - tp->vz) * (o->posZ - tp->vz));
                if (d < bestd) {
                    bestd = d;
                    best = i;
                }
            }

            o->state = 0xA;
            o->turning = 1;
            o->timer = 0xA;
            o->velY = 0x32;
            o->divePoint = best;
            o->turnRate = 0x22;
            o->target.vx = D_80143AC4_divePoints[o->divePoint].vx;
            o->target.vy = D_80143AC4_divePoints[o->divePoint].vy;
            o->target.vz = D_80143AC4_divePoints[o->divePoint].vz;
            o->lookAt = o->target;
            Sound_PlaySE_800878D0(0xBA);
            Sound_PlaySE_800878D0(0xAC);
        }
        break;
    case 10:
        if (o->turning != 0) {
            o->posY += 6;
            break;
        }

        o->turnRate = 0x44;

        if (o->effectC8Frames == 0) {
            o->effectC8Frames = 0x7530;
            TVTower_LoopSEAStart_8013DBA8(0xBC);
        }

        if (o->timer != 0) {
            o->posY += o->velY;
            o->velY -= 0xA;

            if (--o->timer != 0) {
                break;
            }

            memset(&v60, 0, 8);
            v60.vx = o->posX;
            v60.vy = o->posY;
            v60.vz = o->posZ;
            v58 = v60;
            Effect_SpawnRings_800702E4(&v58, D_80143754_shakeRing, 1, 0, 0);
            Effect_Explosion_8006B450(v58.vx, v58.vy, v58.vz);
            Camera_Shake_80048A20(2);
            o->velY = -0xF0;
            TVTower_LoopSEAStop_8013DBD0(0xBC);
            Sound_PlaySE_800878D0(0x80);
            Sound_PlaySE_800878D0(0x79);
            break;
        }

        TVTower_Boss_StepToTarget_801407FC(o, 0x40, 0x20, 0x40);
        o->posY += o->velY;
        o->velY += 0x14;
        if (o->velY > 0) {
            o->velY = 0;
        }

        if (TVTower_Boss_NearTarget_80140794(o, 0x5F4)) {
            o->lookAt.vx = D_800EC2A0_player.posX;
            o->lookAt.vy = D_800EC2A0_player.posY;
            o->lookAt.vz = D_800EC2A0_player.posZ;
        }

        if (TVTower_Boss_NearTarget_80140794(o, 0x60)) {
            o->state = 0xB;
            o->turning = 1;
            o->effectC8Frames = 8;
            o->target.vx = D_800EC2A0_player.posX;
            o->target.vy = D_800EC2A0_player.posY;
            o->target.vz = D_800EC2A0_player.posZ;
        }
        break;
    case 11:
        o->posY -= 0xE;

        if (o->turning == 0) {
            o->state = 0xC;
            o->timer = 0x4E;
            Sound_PlaySE_800878D0(0x81);
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 12:
        pl = &D_800EC2A0_player;
        o->turnRate = 4;
        o->target.vx = pl->posX;
        o->target.vy = pl->posY - 0x100;
        o->target.vz = pl->posZ;
        o->lookAt = o->target;
        o->posY += 8;

        if (--o->timer == 0x2E) {
            TVTower_SetActorAnim_80140948(o, 8);
            TVTower_Boss_RingEffects_80140A90(o);
        }

        if (o->timer == 0) {
            TVTower_SetActorAnim_80140948(o, 1);
            o->state = 0xD;
            o->velY = -0x32;
            o->turnRate = 0xB;
            o->target.vy = -0x1258;
            o->target.vx = pl->posX;
            o->target.vz = pl->posZ;
            o->lookAt = o->target;
            Sound_PlaySE_800878D0(0x8C);
        }
        break;
    case 13:
        TVTower_Boss_StepToTarget_801407FC(o, 0x50, 0, 0x50);
        o->turnRate = 0xB;
        o->posY += o->velY;
        o->velY += 4;

        if (o->posY >= -0x1257) {
            o->velY = 0x14;
            o->state = 0xE;
            o->posY = -0x1258;
            o->effectC8Frames = 0x7530;
            o->target.vy = -0x1258;
            o->target.vx = o->posX + sc[1].vx;
            o->target.vz = o->posZ + sc[1].vz;
            memset(&v60, 0, 8);
            v60.vx = o->posX;
            v60.vy = o->posY;
            v60.vz = o->posZ;
            v58 = v60;
            TVTower_Boss_DropBomb_8013F1B4(&v58);
            Sound_PlaySE_800878D0(0x80);
            Sound_PlaySE_800878D0(0xBA);
        }

        Camera_Shake_80048A20(1);
        break;
    case 14:
        TVTower_Boss_StepToTarget_801407FC(o, 0x50, 0, 0x50);
        o->posY += o->velY;
        o->velY -= 4;
        if (o->velY < 0) {
            o->target.vy = -0x1680;
        }

        o->lookAt = o->target;

        if (o->posY >= -0x1257) {
            o->posY = -0x1258;
        }

        if (o->posY < -0x1680) {
            o->posY = -0x1680;
        }

        if (TVTower_Boss_NearTarget_80140794(o, 0x80)) {
            TVTower_Boss_StartRetreat_80140A18(o);
        }
        break;
    case 15:
        TVTower_Boss_StepToTarget_801407FC(o, 0x40, 0x40, 0x40);

        if (o->animPlaying == 0) {
            TVTower_SetActorAnim_80140948(o, 0);
        }

        if (TVTower_Boss_NearTarget_80140794(o, 0x60)) {
            o->posZ = 0x1400;
            o->state = 0x10;
            o->target.vy = -0x1240;
            o->target.vz = 0x400;
            o->posX = 0;
            o->target.vx = 0;
            o->lookAt = o->target;
            o->turnRate = 0x22;
            o->turning = 1;
            o->velY = -0x1E;
            o->effectC8Frames = 6;
            Sound_PlaySE_800878D0(0x81);
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 16:
        if (o->turning != 0) {
            o->posY += o->velY;
            o->velY += 2;
            if (o->velY >= 0x37) {
                o->velY = 0x36;
            }
        } else {
            if (o->effectC8Frames == 0) {
                o->effectC8Frames = 0x7530;
                TVTower_LoopSEAStart_8013DBA8(0xBC);
            }

            o->velY -= 6;
            if (o->velY < 0x10) {
                o->velY = 0x10;
            }

            o->posY += o->velY;
            {
                s32 ty = -0x1000 - o->posY;
                if (ty >= 0x200) {
                    ty = 0x1FF;
                }

                TVTower_Boss_PushBack_80140BF0(o, ty >> 7, 0);
            }
        }

        if (o->posY >= -0xFFF) {
            o->posY = -0x1000;
            Camera_Shake_80048A20(1);
            memset(&v60, 0, 8);
            v60.vy = -0x1020;
            v60.vx = o->posX;
            v60.vz = o->posZ;
            v58 = v60;
            Effect_SpawnRings_800702E4(&v58, D_80143754_shakeRing, 2, 0, 0);
            o->timer = 0x50;
            o->state = 0;
            TVTower_SetActorAnim_80140948(o, 4);
            TVTower_LoopSEBStop_8013DC38(0xBB);
            TVTower_LoopSEAStop_8013DBD0(0xBC);
            TVTower_LoopSEAStart_8013DBA8(0xBE);
            Sound_PlaySE_800878D0(0x81);
            Sound_PlaySE_800878D0(0x79);
        }
        break;
    }

    if ((*(u32 *)&o->unk70 & 0xFF00FF00) != 0x900) {
        memset(&v60, 0, 8);
        v60.vx = o->lookAt.vx - o->posX;
        v60.vz = o->lookAt.vz - o->posZ;
        o->dir.vy = 0;
        v58 = v60;
        VectorNormalSS(&v58, &v58);
        t = (o->dir.vx * v58.vx + o->dir.vz * v58.vz) >> 12;
        if (rcos(o->turnRate * 2) < t) {
            o->turning = 0;
        }

        if (t < rcos(o->turnRate)) {
            m = (MATRIX *)(sc + 3);
            tc = (o->dir.vz * v58.vx - o->dir.vx * v58.vz) >> 12;
            a = o->turnRate;
            Matrix_Identity_8004639C(m);

            if (tc < 0) {
                a = -a;
            }

            RotMatrixY(a, m);
            ApplyMatrixSV(m, &o->dir, &o->dir);
            VectorNormalSS(&o->dir, &o->dir);
        }
    }

    if (o->state != 0x14) {
        if (o->lookAt.vy < o->posY) {
            o->pitch = (o->pitch + 0xFF5) % 0x1000;
            if ((u32)(o->pitch - 0x801) < 0x6A9) {
                o->pitch = 0xEAA;
            }
        } else if (o->posY < o->lookAt.vy) {
            o->pitch = (o->pitch + 0x100B) % 0x1000;
            if ((u32)(o->pitch - 0x156) < 0x6AA) {
                o->pitch = 0x155;
            }
        } else if (o->pitch != 0) {
            if (o->pitch > 0x800) {
                o->pitch = (o->pitch + 0x100B) % 0x1000;
            } else {
                o->pitch = (o->pitch + 0xFF5) % 0x1000;
            }

            if ((u32)(o->pitch - 0x16) >= 0xFD4) {
                o->pitch = 0;
            }
        }
    }

    o->dir.vy = rsin(o->pitch);
    u = o->dir.vz * o->prevDir.vx;
    u = (u - o->dir.vx * o->prevDir.vz) >> 12;
    // do/while(0): the extra loop depth swaps the registers of u and prevDir.vz; needed for the byte match
    do {
    if (o->dir.vx != o->prevDir.vx || o->dir.vz != o->prevDir.vz) {
        {
            s32 k = u < 0 ? -0xB : 0xB;
            s32 w;

            k += 0x1000;
            w = o->roll;
            w += k;
            o->roll = w % 0x1000;
        }

        if (o->roll < 0x800) {
            if (o->roll >= 0xE4) {
                o->roll = 0xE3;
            }
        } else if (o->roll < 0xF1C) {
            o->roll = 0xF1C;
        }
    } else if (o->roll != 0) {
        if (o->roll < 0x800) {
            o->roll = (o->roll + 0xFF5) % 0x1000;
            if (o->roll > 0x800) {
                o->roll = 0;
            }
        } else {
            o->roll = (o->roll + 0x100B) % 0x1000;
            if (o->roll < 0x800) {
                o->roll = 0;
            }
        }
    }
    } while (0);

    TVTower_Boss_Draw_8013EBC8();
    o->frameCount++;

    if (o->hitCooldown != 0) {
        o->hitCooldown--;
    }

    if (D_80143F04_waitingFlag == 0) {
        if (o->missiles != 0 && (o->frameCount & 3) == 0) {
            memset(&v68, 0, 8);
            v68.vx = o->posX;
            v68.vy = o->posY - 0x100;
            v68.vz = o->posZ;
            v60 = v68;
            TVTower_Boss_LaunchMissile_8013DE7C(&v60);
            o->missiles--;
        }

        if (o->state != 0x17 && (o->hp < 5 || o->state == 0x14)) {
            memset(&v68, 0, 8);
            v68.vx = o->posX + (((u16)RND() >> 8) - 0x80) * 8;
            v68.vy = o->posY - (((RND() >> 6) & 0x3FC) + 0x100);
            v68.vz = o->posZ + (((u16)RND() >> 8) - 0x80) * 8;
            v60 = v68;
            Effect_Spawn_80069918(7, &v60);

            if (o->state >= 0x15) {
                Effect_Spawn_80069918(((RND() >> 8) & 3) ? 0x27 : 0x102, &v60);
            }

            Effect_SpawnPuff_8006D5A8(&v60);
        }

        if (o->effectC8Frames != 0) {
            o->effectC8Frames--;
            v68.vx = o->posX + o->dir.vz / 4;
            v68.vy = o->posY - 0x1A4;
            v68.vz = o->posZ - o->dir.vx / 4;
            Effect_SpawnFrom_8006974C(0xC8, &v68, D_80143718_effectScripts, 0);
            v68.vx = o->posX - o->dir.vz / 4;
            v68.vz = o->posZ + o->dir.vx / 4;
            Effect_SpawnFrom_8006974C(0xC8, &v68, D_80143718_effectScripts, 0);
        }
    }

    o->prevDir = o->dir;
    TVTower_Boss_UpdateMissiles_8013DF68(o);
    TVTower_UpdateDebris_8013D6BC();
    TVTower_Boss_UpdateChargeEffect_8013E6E4();
    TVTower_Boss_UpdateDrones_8013F8B8();
    TVTower_Boss_UpdateBomb_8013F240();
    TVTower_Boss_UpdateGroundWaves_8013EE1C(o);
}
