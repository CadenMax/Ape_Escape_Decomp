#include "ctx.h"
#include "effect.h"
#include "player.h"
#include "game.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

typedef struct {
    u8 pad0[0xA];
    u16 y;                              // 0x0A area box y, its base (y grows down: the top is y - sizeY)
    u8 padC[4];
    u16 sizeY;                          // 0x10 area box height (the top is y - sizeY)
} UnkStruct1F8003D4;

extern WaterEffect D_800BAE38_playerEffect;
extern Player D_800EC2A0_player;
extern s16 D_800B4E50_waterSurfaceY;
extern u8 D_800E69C2_camLookMode;
extern s32 D_800EC310_playerStateFlags;
extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern u16 D_800BAE3C_waterEffectSurfaceY;
extern u8 D_800B1E04_waterRing[];
extern u8 D_800B4E40_playerFootPoint[];

extern int abs(int);
extern void Room_AreaAt_80079858(s32, s32, s32);
extern void memset(void *, s32, s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Sound_PlaySE_800878D0(s32);
extern void Player_SplashOut_8006B9B0(void);
extern void Effect_SpawnWaterGlow_8006EF68(void *);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);

// Per-frame water effects: tracks entering a water zone (area >> 12 == 1; splash 0x101 + SE 0x9D when |moveY| >= 0x11 with the ground 0x31-0x8F below), splash effects 0x12/0x15 while splashTimer runs, droplets 0x11 while dripTimer runs, Player_SplashOut, water glows (Effect_SpawnWaterGlow) and rings at waterY, and wake 0x14 at the feet while moving.
void Player_UpdateWaterEffects_8006BA8C(void) {
    UnkStruct1F8003D4 *p = (UnkStruct1F8003D4 *)0x1F8003D4;
    Vec8 pos;
    Vec8 pos2;
    Vec8 ringPos;
    Vec8 ringTmp;
    s16 temp;
    s32 flag;
    s32 flag2;
    s32 v;
    s32 d;
    s32 n;
    u32 rnd;

    flag = (D_800EC2A0_player.area >> 12) == 1;
    if (flag != D_800BAE38_playerEffect.inWater && flag != 0) {
        Room_AreaAt_80079858(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
        temp = p->y - p->sizeY;
        D_800BAE38_playerEffect.surfaceY = temp;
        D_800B4E50_waterSurfaceY = temp;
        v = abs(D_800EC2A0_player.moveY);
        if (v >= 0x11) {
            d = D_800EC2A0_player.groundY - D_800EC2A0_player.posY;
            if (d < 0x90) {
                if (d >= 0x31) {
                    memset(&pos2, 0, 8);
                    pos2.vx = D_800EC2A0_player.posX;
                    pos2.vy = D_800BAE38_playerEffect.surfaceY;
                    pos2.vz = D_800EC2A0_player.posZ;
                    pos = pos2;
                    Effect_Spawn_80069918(0x101, &pos);
                    Sound_PlaySE_800878D0(0x9D);
                    D_800BAE38_playerEffect.dripTimer = 0;
                }
            }
        }
    }

    D_800BAE38_playerEffect.inWater = flag;

    if (D_800E69C2_camLookMode == 1) {
        return;
    }

    if (D_800BAE38_playerEffect.splashTimer != 0) {
        D_800BAE38_playerEffect.splashTimer--;
        pos.vx = D_800EC2A0_player.posX;
        pos.vy = D_800EC2A0_player.posY - 0x80;
        pos.vz = D_800EC2A0_player.posZ;
        Effect_Spawn_80069918(0x12, &pos);
        Effect_Spawn_80069918(0x15, &pos);
    }

    if (D_800BAE38_playerEffect.dripTimer != 0) {
        n = 3;

        if ((D_800EC310_playerStateFlags & 0xF0) == 0x40 || D_800BAE38_playerEffect.dripTimer < 10) {
            n = 1;
        }

        for (; n > 0; n--) {
            pos2.vx = D_800EC2A0_player.posX + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x7F) - 0x3F;
            pos2.vy = D_800EC2A0_player.posY - (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x7F);
            pos2.vz = D_800EC2A0_player.posZ + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x7F) - 0x3F;
            Effect_Spawn_80069918(0x11, &pos2);
        }

        D_800BAE38_playerEffect.dripTimer--;
    }

    if (D_800BAE38_playerEffect.inWater != 0) {
        flag2 = (D_800EC2A0_player.moveX != 0) | (D_800EC2A0_player.moveZ != 0);

        if (D_800EC2A0_player.posY - 0x100 < D_800EC2A0_player.waterY && D_800EC2A0_player.waterY < D_800EC2A0_player.posY - 0x40) {
            if ((D_800EC2A0_player.stateFlags & 0xF0) == 0x40 && D_800EC2A0_player.moveY < 0 && D_800BAE38_playerEffect.dripTimer == 0 &&
                D_800EC2A0_player.posY - D_800EC2A0_player.waterY < 0xC8) {
                Player_SplashOut_8006B9B0();
            }

            if (!(D_800EC410_game.frame & 1)) {
                memset(&ringTmp, 0, 8);
                ringTmp.vx = D_800EC2A0_player.posX;
                ringTmp.vy = D_800EC2A0_player.waterY;
                ringTmp.vz = D_800EC2A0_player.posZ;
                ringPos = ringTmp;
                Effect_SpawnWaterGlow_8006EF68(&ringPos);
                rnd = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = rnd;

                if (((rnd >> 8) & 3) == 0) {
                    Effect_SpawnRings_800702E4(&ringPos, D_800B1E04_waterRing, 1, 0, 0);
                }

                if (flag2 || D_800BAE38_playerEffect.splashTimer) {
                    Effect_Spawn_80069918(0x14, D_800B4E40_playerFootPoint);
                }
            }
        }

        if (D_800EC2A0_player.posY - 0x80 < D_800EC2A0_player.waterY) {
            rnd = D_800AE9D2_rand2 * 5 + 1;
            D_800AE9D2_rand2 = rnd;

            if (((rnd >> 8) & 0x1F) == 0) {
                ringPos.vx = D_800EC2A0_player.posX;
                ringPos.vy = D_800BAE3C_waterEffectSurfaceY;
                ringPos.vz = D_800EC2A0_player.posZ;
                Effect_SpawnRings_800702E4(&ringPos, D_800B1E04_waterRing, 1, 0, 0);
            }
        }

        if (D_800EC2A0_player.waterY < D_800EC2A0_player.posY - 0x80) {
            if (flag2 || D_800BAE38_playerEffect.splashTimer) {
                Effect_Spawn_80069918(0x14, D_800B4E40_playerFootPoint);
            }
        }
    }
}
