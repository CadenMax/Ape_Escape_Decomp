#include "ctx.h"
#include "finalget.h"
#include "player.h"

typedef struct Start {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Start;

extern FinalGetBoss D_80142338_boss;
extern FinalGetCtl D_80142320_bossCtl;
extern u8 D_80142321_bossState;
extern SVECTOR D_80142310_bossCenter;
extern Start D_80141CC0_teleportPoints[];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern u8 D_80142100_teleportOutRings[];
extern u8 D_801420AC_burstRing[];
extern u8 D_80142154_teleportInRing[];
extern u8 D_801421A8_chargeRing[];

extern void FinalGet_BossPhase2Update_80140FFC(void);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void FinalGet_SetBossState_8013F398(s8);
extern void FinalGet_SetBossAnim_8013F3A4(FinalGetBoss *, s32);
extern void FinalGet_LoopSEStart_8013D9B8(s32);
extern void FinalGet_LoopSEStop_8013D9E0(s32);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void FinalGet_EffectBurst_8013DFB0(SVECTOR *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void FinalGet_ChargeLinesSpawn_8013EEC0(FinalGetBoss *, s32);
extern void FinalGet_ShockwaveFire_8013E044(SVECTOR *);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);
extern void Effect_Explosion_8006B450(s32, s32, s32);
extern void FinalGet_ChunksBurst_8013D364(SVECTOR *);
extern void Camera_Shake_80048A20(s32);
extern void FinalGet_RumbleStrong_8013D89C(void);
extern void FinalGet_BossPhase2Init_80140E70(void);
extern void Effect_SpawnZigzag_80070BD0(SVECTOR *, s32, s32, s32);
extern void FinalGet_StepBossAnim_8013F3DC(FinalGetBoss *);
extern void FinalGet_BossDrawScaled_8013DDC4(FinalGetBoss *);
extern void FinalGet_ShockwaveUpdate_8013E120(void);
extern void FinalGet_ChunksUpdate_8013D4CC(void);
extern void FinalGet_FloorDebrisUpdate_801409D4(void);
extern void FinalGet_ChargeLinesUpdate_8013F06C(FinalGetBoss *);

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void FinalGet_BossUpdate_8013F464(void) {
    FinalGetBoss *o;
    SVECTOR v18;
    SVECTOR v20;
    SVECTOR v28;
    s32 i;
    u8 prev;
    s32 r;
    u8 s;

    o = &D_80142338_boss;

    if (D_80142320_bossCtl.inactive != 0) {
        return;
    }

    if (D_80142320_bossCtl.state >= 0x14) {
        FinalGet_BossPhase2Update_80140FFC();
        return;
    }

    D_80142310_bossCenter.vx = o->posX;
    D_80142310_bossCenter.vy = o->posY - 0x24E;
    D_80142310_bossCenter.vz = o->posZ;

    if (D_80142320_bossCtl.state != 0x13) {
        v18.vx = D_800EC2A0_player.posX - D_80142310_bossCenter.vx;
        v18.vy = 0;
        v18.vz = D_800EC2A0_player.posZ - D_80142310_bossCenter.vz;
        VectorNormalSS(&v18, &o->dir);
    }

    switch (D_80142320_bossCtl.state) {
    case 1:
        FinalGet_SetBossAnim_8013F3A4(o, 0);

        if (o->idleMode == 0) {
            if (((RND() >> 8) & 0x3F) == 0) {
                FinalGet_SetBossState_8013F398(0xA);
                FinalGet_SetBossAnim_8013F3A4(o, 2);
                FinalGet_LoopSEStart_8013D9B8(0xAE);
            }
        } else if (o->idleTimer != 0) {
            if (--o->idleTimer == 0) {
                o->idleMode--;
                FinalGet_SetBossState_8013F398(2);
                FinalGet_SetBossAnim_8013F3A4(o, 7);
                o->animHold = 1;
                D_80142320_bossCtl.timer = 0;
                Effect_SpawnGlow_8006EDD8(&D_80142310_bossCenter, 1, -0x44C, 8);
                Effect_SpawnGlow_8006EDD8(&D_80142310_bossCenter, 1, -0x1C2, 0);

                for (i = 3; i > 0; i--) {
                    v20.vx = (RND() >> 4) & 0xFF0;
                    v20.vy = (RND() >> 4) & 0xFF0;
                    v20.vz = (RND() >> 4) & 0xFF0;
                    Effect_SpawnRings_800702E4(&D_80142310_bossCenter, D_80142100_teleportOutRings, 1, i * 2, &v20);
                }

                Sound_PlaySE_800878D0(0xAD);
                o->invuln = 0;
            }
        }
        break;
    case 2:
        if (++D_80142320_bossCtl.timer >= 0xC) {
            FinalGet_EffectBurst_8013DFB0(&D_80142310_bossCenter);
            FinalGet_SetBossState_8013F398(3);
            Effect_Spawn_80069918(0x112, &D_80142310_bossCenter);
            D_80142320_bossCtl.timer = 0;
            Effect_SpawnRings_800702E4(&D_80142310_bossCenter, D_801420AC_burstRing, 2, 6, 0);
        }
        break;
    case 3:
        if (++D_80142320_bossCtl.timer >= 0x1E) {
            prev = o->point;
            do {
                r = (RND() >> 8) & 7;
            } while (prev == r);

            o->point = r;
            o->posX = D_80141CC0_teleportPoints[r].x;
            o->posY = D_80141CC0_teleportPoints[r].y;
            o->posZ = D_80141CC0_teleportPoints[r].z;
            D_80142320_bossCtl.timer = 0;
            FinalGet_SetBossState_8013F398(4);
            FinalGet_SetBossAnim_8013F3A4(o, 8);
            o->animHold = 1;
            Sound_PlaySE_800878D0(0xAC);
        }
        break;
    case 4:
        if (++D_80142320_bossCtl.timer == 1) {
            Effect_SpawnGlow_8006EDD8(&D_80142310_bossCenter, 1, 0x400, 8);
            Effect_SpawnGlow_8006EDD8(&D_80142310_bossCenter, 1, 0x258, 0);
            Effect_SpawnRings_800702E4(&D_80142310_bossCenter, D_80142154_teleportInRing, 2, 6, 0);
        }

        if (D_80142320_bossCtl.timer >= 0x10) {
            FinalGet_EffectBurst_8013DFB0(&D_80142310_bossCenter);
            FinalGet_SetBossState_8013F398(1);
            o->idleMode = 0;
        }
        break;
    case 10:
        if (o->animPlaying == 0) {
            FinalGet_SetBossState_8013F398(0xB);
            FinalGet_SetBossAnim_8013F3A4(o, 3);
            D_80142320_bossCtl.timer = 0x28;
            FinalGet_ChargeLinesSpawn_8013EEC0(o, 1);
        }
        break;
    case 11:
        if (--D_80142320_bossCtl.timer == 0) {
            FinalGet_SetBossState_8013F398(0xC);
            FinalGet_SetBossAnim_8013F3A4(o, 4);
            D_80142320_bossCtl.timer = 0;
            FinalGet_LoopSEStop_8013D9E0(0xAE);
            FinalGet_LoopSEStart_8013D9B8(0xAF);
            Sound_PlaySE_800878D0(0xB2);
        }
        break;
    case 12:
        D_80142320_bossCtl.timer++;

        if (o->animPlaying == 0) {
            FinalGet_SetBossState_8013F398(0xD);
            FinalGet_SetBossAnim_8013F3A4(o, 5);
            D_80142320_bossCtl.timer = 0x78;
            Effect_SpawnGlow_8006EDD8(&D_80142310_bossCenter, 1, 0x136, 0);
            FinalGet_ShockwaveFire_8013E044(&D_80142310_bossCenter);
            Effect_Spawn_80069918(0x112, &D_80142310_bossCenter);
            Effect_SpawnRings_800702E4(&D_80142310_bossCenter, D_801420AC_burstRing, 1, 0, &o->dir);
            FinalGet_LoopSEStop_8013D9E0(0xAF);
            FinalGet_LoopSEStart_8013D9B8(0xB0);
        }
        break;
    case 13:
        if (--D_80142320_bossCtl.timer == 0) {
            FinalGet_SetBossState_8013F398(0xE);
            FinalGet_SetBossAnim_8013F3A4(o, 6);
            FinalGet_LoopSEStop_8013D9E0(0xB0);
        }
        break;
    case 14:
        if (o->animPlaying == 0) {
            FinalGet_SetBossState_8013F398(1);
            FinalGet_SetBossAnim_8013F3A4(o, 0);
            o->idleMode = 1;
            o->idleTimer = ((RND() >> 8) & 0x1F) + 0x3C;
        }
        break;
    case 18:
        if (o->animPlaying == 0) {
            FinalGet_SetBossState_8013F398(1);
            FinalGet_SetBossAnim_8013F3A4(o, 0);
        }
        break;
    case 19:
        o->radius = 1;
        o->height = 1;
        v20.vx = D_80142310_bossCenter.vx + ((RND() >> 8) - 0x80);
        v20.vy = D_80142310_bossCenter.vy + (((RND() >> 8) - 0x80) << 1);
        v20.vz = D_80142310_bossCenter.vz + ((RND() >> 8) - 0x80);
        Effect_SpawnPuff_8006D5A8(&v20);
        Effect_Spawn_80069918(7, &v20);

        if (((RND() >> 8) & 7) == 0) {
            Effect_Spawn_80069918(0x102, &v20);
            Sound_PlaySE_800878D0(0x6C);
        }

        v20.vy = 0;
        v20.vx = -0x100 - o->posX;
        v20.vz = -0x100 - o->posZ;
        VectorNormalSS(&v20, &v20);
        o->posY += o->velY;
        o->posX += (s16)(v20.vx / 96);
        o->posZ += (s16)(v20.vz / 96);

        if (o->velY < 0x20) {
            o->velY += 2;
        }

        o->bob = 0;

        if (o->posY >= -0x980) {
            v28.vx = o->posX;
            v28.vy = -0xA40;
            v28.vz = o->posZ;
            Effect_Explosion_8006B450(v28.vx, -0xA40, v28.vz);
            FinalGet_ChunksBurst_8013D364(&v28);
            Camera_Shake_80048A20(2);
            Sound_PlaySE_800878D0(0x6C);
            FinalGet_RumbleStrong_8013D89C();
            FinalGet_BossPhase2Init_80140E70();
            FinalGet_SetBossState_8013F398(0x14);
            o->velX = v20.vx / 128;
            o->velY = -0x30;
            o->velZ = v20.vz / 128;
            o->invuln = 0;
        }
        break;
    }

    if (D_80142320_bossCtl.state == 0xB || D_80142320_bossCtl.state == 0xC) {
        if (D_80142320_bossCtl.state == 0xB) {
            if (D_80142320_bossCtl.timer & 1) {
                v20.vx = (RND() >> 4) & 0xFF0;
                v20.vy = (RND() >> 4) & 0xFF0;
                v20.vz = (RND() >> 4) & 0xFF0;
                Effect_SpawnRings_800702E4(&D_80142310_bossCenter, D_801421A8_chargeRing, 1, 0, &v20);
            }

            if ((D_80142320_bossCtl.timer & 3) == 0) { // the teleport-in template also serves the charge state
                v20.vx = (RND() >> 4) & 0xFF0;
                v20.vy = (RND() >> 4) & 0xFF0;
                v20.vz = (RND() >> 4) & 0xFF0;
                Effect_SpawnRings_800702E4(&D_80142310_bossCenter, D_80142154_teleportInRing, 1, 0, &v20);
            }
        }

        Effect_SpawnZigzag_80070BD0(&D_80142310_bossCenter, 0, 0x101, 0xBB8);
    }

    if (o->invuln != 0) {
        o->invuln--;
    }

    if ((o->contact >> 28) == 0xB) {
        s = D_80142321_bossState;
        if (s == 1 && o->invuln == 0) {
            FinalGet_ChunksBurst_8013D364(&D_80142310_bossCenter);
            Camera_Shake_80048A20(1);

            if (--o->hp == 0) {
                Sound_PlaySE_800878D0(0xB3);
                Sound_PlaySE_800878D0(0x6C);
                FinalGet_SetBossState_8013F398(0x13);
                o->velY = -0x1E;
            } else {
                Effect_Explosion_8006B450(D_80142310_bossCenter.vx, D_80142310_bossCenter.vy, D_80142310_bossCenter.vz);
                FinalGet_SetBossState_8013F398(0x12);
                FinalGet_SetBossAnim_8013F3A4(o, 1);
                o->animHold = s;
                Sound_PlaySE_800878D0(0x6C);
                Sound_PlaySE_800878D0(0xB3);
            }

            o->invuln = 0xFFFF;
            FinalGet_RumbleStrong_8013D89C();
        } else {
            Effect_Spawn_80069918(0x117, &D_80142310_bossCenter);
            Camera_Shake_80048A20(0);
            Sound_PlaySE_800878D0(0x60);
            FinalGet_RumbleStrong_8013D89C();

            if (o->invuln < 0x10) {
                o->invuln = 0x10;
            }
        }
    }

    FinalGet_StepBossAnim_8013F3DC(o);
    FinalGet_BossDrawScaled_8013DDC4(o);
    FinalGet_ShockwaveUpdate_8013E120();
    FinalGet_ChunksUpdate_8013D4CC();
    FinalGet_FloorDebrisUpdate_801409D4();
    FinalGet_ChargeLinesUpdate_8013F06C(o);
}
