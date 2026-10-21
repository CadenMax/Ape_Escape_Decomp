#include "ctx.h"
#include "finalget.h"
#include "player.h"
#include "game.h"

extern FinalGetBoss D_80142338_boss;
extern FinalGetCtl D_80142320_bossCtl;
extern u8 D_80142321_bossState;
extern u8 D_80142322_orbLaunchSE;
extern u8 D_80142323_drawDefeated;
extern SVECTOR D_80142318_bossCenterP2;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern u8 D_80141F88_effectScripts[];

extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 SquareRoot0(s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void FinalGet_SetBossState_8013F398(s8);
extern void FinalGet_SetBossAnim_8013F3A4(FinalGetBoss *, s32);
extern void FinalGet_StepBossAnim_8013F3DC(FinalGetBoss *);
extern void FinalGet_BossDrawScaled_8013DDC4(FinalGetBoss *);
extern void Shadow_Draw_8001F624(s32 *, s32, s32, s32);
extern void FinalGet_ShieldRestore_80140F68(FinalGetBoss *, SVECTOR *);
extern void FinalGet_ShieldBreak_80140F08(FinalGetBoss *, SVECTOR *);
extern void Effect_DrawTexturedSphere_8006E614(SVECTOR *, s32, s32, s32);
extern void Effect_SpawnZigzag_80070BD0(SVECTOR *, s32, s32, s32);
extern s32 FinalGet_OrbSpawn_80140020(void);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern void Collision_GetShape_800721D0(s32);
extern void Collision_GetType_80072214(s32);
extern void FinalGet_ChunksBurst_8013D364(SVECTOR *);
extern void Camera_Shake_80048A20(s32);
extern void Effect_Explosion_8006B450(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Collision_Remove_80072078(s32 *);
extern void Collision_Set_80071EA4(s32, s32 *, FinalGetBoss *);
extern void FinalGet_RumbleStrong_8013D89C(void);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void FinalGet_FloorDebrisSpawn_801407E4(SVECTOR *, s32);
extern void FinalGet_RumbleMid_80140794(void);
extern void FinalGet_ChunksUpdate_8013D4CC(void);
extern void FinalGet_FloorDebrisUpdate_801409D4(void);
extern void FinalGet_ChargeLinesUpdate_8013F06C(FinalGetBoss *);
extern void FinalGet_OrbsUpdate_801400F4(void);

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// At hp 0 the boss is re-registered as collision type 3 (monkey). The net's capture contact then reaches Game_Transition(0x21), which runs FinalGet_CaptureStart.
void FinalGet_BossPhase2Update_80140FFC(void) {
    FinalGetBoss *o;
    SVECTOR v10;
    SVECTOR v18;
    SVECTOR v20;
    SVECTOR v28;
    MATRIX m;
    SVECTOR pad;
    s32 dist;
    s32 dx;
    s32 dz;
    s32 d;
    s32 k;
    s32 w;
    s32 ang;
    s32 i;
    s32 e;
    s32 a;
    s32 b;
    s32 c;

    o = &D_80142338_boss;
    v10.vy = 0;
    D_80142318_bossCenterP2.vx = o->posX;
    D_80142318_bossCenterP2.vy = o->posY - 0x80;
    D_80142318_bossCenterP2.vz = o->posZ;
    v10.vx = D_800EC2A0_player.posX - D_80142318_bossCenterP2.vx;
    v10.vz = D_800EC2A0_player.posZ - D_80142318_bossCenterP2.vz;
    dist = SquareRoot0(VectorNormalSS(&v10, &v10));

    if ((D_80142320_bossCtl.state >= 0x16 && D_80142320_bossCtl.state < 0x19) || (o->undefeated == 0 && D_80142320_bossCtl.capture == 0)) {
        if ((D_800EC410_game.frame & 3) == 0) {
            Effect_SpawnFrom_8006974C(0xD0, &D_80142318_bossCenterP2, D_80141F88_effectScripts, 0);
        } else if ((D_800EC410_game.frame & 3) == 2) {
            Effect_SpawnFrom_8006974C(0xD1, &D_80142318_bossCenterP2, D_80141F88_effectScripts, 0);
        }
    }

    if (o->undefeated == 0) {
        if (D_80142323_drawDefeated != 0) {
            if ((*(u32 *)&o->anim & 0xFFFFFF) == 5) {
                FinalGet_SetBossAnim_8013F3A4(o, 6);
            }

            FinalGet_StepBossAnim_8013F3DC(o);
            FinalGet_BossDrawScaled_8013DDC4(o);
            Shadow_Draw_8001F624(&o->posX, -0xA00, 0x40, 0);
        }

        return;
    }

    switch (D_80142321_bossState) {
    case 0x16:
        if (o->animPlaying == 0) {
            FinalGet_SetBossState_8013F398(0x17);
            FinalGet_SetBossAnim_8013F3A4(o, 2);
            o->animHold = 1;
        }
        break;
    case 0x17:
        if (o->animPlaying == 0) {
            FinalGet_SetBossState_8013F398(0x18);
            FinalGet_SetBossAnim_8013F3A4(o, 3);
            o->animHold = 1;
        }
        break;
    case 0x18:
        if (o->animPlaying == 0) {
            FinalGet_SetBossState_8013F398(0x19);
            FinalGet_SetBossAnim_8013F3A4(o, 4);
            o->animHold = 1;
        }
        break;
    case 0x19:
        if (o->animPlaying == 0) {
            FinalGet_SetBossState_8013F398(0x15);
            FinalGet_SetBossAnim_8013F3A4(o, 0);
            FinalGet_ShieldRestore_80140F68(o, &D_80142318_bossCenterP2);
        }
        break;
    case 0x14:
        FinalGet_SetBossAnim_8013F3A4(o, 0);
        o->posX += o->velX;
        o->posY += o->velY;
        o->posZ += o->velZ;
        o->velY += 6;

        if (o->posY >= -0xA00) {
            o->posY = -0xA00;
            FinalGet_SetBossState_8013F398(0x15);
            FinalGet_SetBossAnim_8013F3A4(o, 0);
            o->timer = 0x78;
        }
        break;
    case 0x15:
        FinalGet_SetBossAnim_8013F3A4(o, 0);
        o->posX += o->knockX;
        o->posZ += o->knockZ;
        o->knockX = o->knockX * 7 / 8;
        o->knockZ = o->knockZ * 7 / 8;

        if (((RND() >> 8) & 0x3F) == 0 ||
            (dx = o->targetX - o->posX, dz = o->targetZ - o->posZ, dx * dx + dz * dz < 0x2400)) {
            o->targetY = 0;
            o->targetX = ((((RND() >> 8) - 0x80) * 19) >> 1) - 0x100;
            o->targetZ = ((((RND() >> 8) - 0x80) * 19) >> 1) - 0x100;
        }

        if (dist < 0x320) {
            d = o->hp * 20;
            e = o->shield * 8 + 0x226;
            d += e;
            if (d < 0x190) {
                d = 0x190;
            }

            o->velX -= v10.vx / d;
            o->velZ -= v10.vz / d;
        } else {
            v18.vy = 0;
            v18.vx = o->targetX - o->posX;
            v18.vz = o->targetZ - o->posZ;
            VectorNormalSS(&v18, &v18);
            o->velX += v18.vx / 800;
            o->velZ += v18.vz / 800;
        }

        o->velX = (o->velX < -0x50) ? -0x50 : (o->velX > 0x50) ? 0x50 : o->velX;
        o->velZ = (o->velZ < -0x50) ? -0x50 : (o->velZ > 0x50) ? 0x50 : o->velZ;
        o->posX += o->velX;
        o->posZ += o->velZ;
        o->velX = o->velX * 7 / 8;
        o->velZ = o->velZ * 7 / 8;
        v20.vy = 0;
        v20.vx = o->posX + 0x100;
        v20.vz = o->posZ + 0x100;

        if (VectorNormalSS(&v20, &v20) > 0x240000) {
            o->posX = ((v20.vx * 3) >> 3) - 0x100;
            o->posZ = ((v20.vz * 3) >> 3) - 0x100;
        }

        o->pulse++;

        if (o->shield != 0) {
            k = o->pulse & 0x1F;
            if (k >= 0x10) {
                k = 0x1F - k;
            }

            w = o->shield * 10 + 0x32;

            if (!(o->invuln & 1)) {
                a = k * 4;
                Effect_DrawTexturedSphere_8006E614(&D_80142318_bossCenterP2, w + a, 1, ((a + 0x18) << 16) | ((c = (b = k * 2) + 0x18) << 8) | 0x18);
                Effect_DrawTexturedSphere_8006E614(&D_80142318_bossCenterP2, w + c, 5, ((b + 0x30) << 16) | ((a + 0x30) << 8) | 0x30);
            }

            if (!(o->pulse & 2)) {
                Effect_SpawnZigzag_80070BD0(&D_80142318_bossCenterP2, 0, 0, (w >> 1) + k * 4);
            }

            Effect_SpawnFrom_8006974C(0xCE, &D_80142318_bossCenterP2, D_80141F88_effectScripts, 0);
            o->radius = w;
        }
        break;
    }

    if (o->timer != 0 && D_80142321_bossState == 0x15) {
        if (--o->timer == 0 && o->shield == 0) {
            FinalGet_ShieldRestore_80140F68(o, &D_80142318_bossCenterP2);
        }
    }

    if (dist < 0x600 && o->timer == 0) {
        o->timer = 0x14;

        if (FinalGet_OrbSpawn_80140020()) {
            o->timer = 0x12C;
            D_80142322_orbLaunchSE = 1;
        } else {
            for (i = 0x10; i > 0; i--) {
                Effect_SpawnFrom_8006974C(0xCD, &D_80142318_bossCenterP2, D_80141F88_effectScripts, 0);
                Effect_Spawn_80069918(0x2E, &D_80142318_bossCenterP2);
            }
        }

        if (--o->shield == 0) {
            FinalGet_ShieldBreak_80140F08(o, &D_80142318_bossCenterP2);
            o->timer = o->hp * 16 + 0x96;
        }
    }

    v20 = o->dir;
    v28.vy = 0;
    v28.vx = o->velX;
    v28.vz = o->velZ;
    VectorNormalSS(&v28, &v28);

    if (((v20.vx * v28.vx + v20.vz * v28.vz) >> 12) < 0xFC2) {
        if (v20.vz * v28.vx - v20.vx * v28.vz < 0) {
            ang = -0x71;
        } else {
            ang = 0x71;
        }

        Matrix_Identity_8004639C(&m);
        RotMatrixY(ang, &m);
        ApplyMatrixSV(&m, &v20, &o->dir);
        VectorNormalSS(&o->dir, &o->dir);
    }

    if (o->invuln != 0) {
        o->invuln--;
    }

    if ((o->contact >> 28) == 0xB && o->invuln == 0) {
        Collision_GetShape_800721D0(*(u16 *)&o->contact & 0xFFF);
        Collision_GetType_80072214(*(u16 *)&o->contact & 0xFFF);

        if (o->shield == 0) {
            FinalGet_ChunksBurst_8013D364(&D_80142318_bossCenterP2);
            Camera_Shake_80048A20(0);
            Effect_Explosion_8006B450(D_80142318_bossCenterP2.vx, D_80142318_bossCenterP2.vy, D_80142318_bossCenterP2.vz);
            FinalGet_SetBossState_8013F398(0x16);
            FinalGet_SetBossAnim_8013F3A4(o, 1);
            o->animHold = 1;
            D_80142320_bossCtl.timer = 0x1E;
            o->invuln = 0x78;
            o->knockX = -v10.vx / 48;
            o->knockZ = -v10.vz / 48;
            Sound_PlaySE_800878D0(0xB3);
            Sound_PlaySE_800878D0(0x6C);

            if (--o->hp == 0) {
                o->undefeated = 0;
                Collision_Remove_80072078(&o->posX);
                FinalGet_SetBossAnim_8013F3A4(o, 5);
                FinalGet_SetBossState_8013F398(0x1A);
                Collision_Set_80071EA4(3, &o->posX, o);
                o->collFlags = -0x8000;
                o->radius = 0x80;
                o->hitWord = 0;
                o->height = 0x100;
            }

            FinalGet_RumbleStrong_8013D89C();
        } else {
            Effect_Spawn_80069918(0x112, &D_80142318_bossCenterP2);
            Effect_Spawn_80069918(0x109, &D_80142318_bossCenterP2);
            Effect_SpawnGlow_8006EDD8(&D_80142318_bossCenterP2, 1, 0x200, 0);
            o->invuln = 0x18;
            o->knockX = -v10.vx / 32;
            o->knockZ = -v10.vz / 32;
            Sound_PlaySE_800878D0(0x60);
            Sound_PlaySE_800878D0(0x69);
            FinalGet_FloorDebrisSpawn_801407E4(&D_80142318_bossCenterP2, 0x20);

            if (o->shield != 0) {
                o->shield -= 2;
                if (o->shield <= 0) {
                    FinalGet_ShieldBreak_80140F08(o, &D_80142318_bossCenterP2);
                }
            }

            FinalGet_RumbleMid_80140794();
        }
    }

    if (o->hp < 4) {
        Effect_Spawn_80069918(7, &D_80142318_bossCenterP2);
    }

    FinalGet_StepBossAnim_8013F3DC(o);
    FinalGet_BossDrawScaled_8013DDC4(o);
    Shadow_Draw_8001F624(&o->posX, -0xA00, 0x40, 0);
    FinalGet_ChunksUpdate_8013D4CC();
    FinalGet_FloorDebrisUpdate_801409D4();
    FinalGet_ChargeLinesUpdate_8013F06C(o);
    FinalGet_OrbsUpdate_801400F4();
}
