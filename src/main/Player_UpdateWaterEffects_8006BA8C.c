#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4;
} UnkStruct800BAE38;

typedef struct {
    u8 pad0[0xA];
    u16 unkA;
    u8 padC[4];
    u16 unk10;
} UnkStruct1F8003D4;

extern UnkStruct800BAE38 D_800BAE38_waterFx;
extern Player D_800EC2A0_player;
extern s16 D_800B4E50;
extern u8 D_800E69C2_camLookMode;
extern s32 D_800EC310_playerStateFlags;
extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern u16 D_800BAE3C;
extern u8 D_800B1E04[];
extern u8 D_800B4E40_playerFootPoint[];

extern int abs(int);
extern void Room_AreaAt_80079858(s32, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Sound_PlaySE_800878D0(s32);
extern void Player_SplashOut_8006B9B0(void);
extern void Effect_SpawnRipple_8006EF68(void *);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);

// // Per-frame water effects: tracks entering a water zone (area >> 12 == 1; splash 0x101 + SE 0x9D on a fast fall), Player_SplashOut, droplets 0x11, surface ripples/rings at waterY and wake 0x14 while moving.
void Player_UpdateWaterEffects_8006BA8C(void) {
    UnkStruct1F8003D4 *p = (UnkStruct1F8003D4 *)0x1F8003D4;
    Vec8 sp18;
    Vec8 sp20;
    Vec8 sp28;
    Vec8 sp30;
    s16 temp;
    s32 flag;
    s32 flag2;
    s32 v;
    s32 d;
    s32 n;
    u32 rnd;

    flag = (D_800EC2A0_player.area >> 12) == 1;
    if (flag != D_800BAE38_waterFx.unk3 && flag != 0) {
        Room_AreaAt_80079858(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
        temp = p->unkA - p->unk10;
        D_800BAE38_waterFx.unk4 = temp;
        D_800B4E50 = temp;
        v = abs(D_800EC2A0_player.moveY);
        if (v >= 0x11) {
            d = D_800EC2A0_player.groundY - D_800EC2A0_player.posY;
            if (d < 0x90) {
                if (d < 0x31) {
                    goto end;
                }
                func_800A3820(&sp20, 0, 8);
                sp20.vx = D_800EC2A0_player.posX;
                sp20.vy = D_800BAE38_waterFx.unk4;
                sp20.vz = D_800EC2A0_player.posZ;
                sp18 = sp20;
                Effect_Spawn_80069918(0x101, &sp18);
                Sound_PlaySE_800878D0(0x9D);
                D_800BAE38_waterFx.unk1 = 0;
            }
        }
    }
end:
    D_800BAE38_waterFx.unk3 = flag;
    if (D_800E69C2_camLookMode == 1) {
        return;
    }
    if (D_800BAE38_waterFx.unk0 != 0) {
        D_800BAE38_waterFx.unk0--;
        sp18.vx = D_800EC2A0_player.posX;
        sp18.vy = D_800EC2A0_player.posY - 0x80;
        sp18.vz = D_800EC2A0_player.posZ;
        Effect_Spawn_80069918(0x12, &sp18);
        Effect_Spawn_80069918(0x15, &sp18);
    }
    if (D_800BAE38_waterFx.unk1 != 0) {
        n = 3;
        if ((D_800EC310_playerStateFlags & 0xF0) == 0x40 || D_800BAE38_waterFx.unk1 < 10) {
            n = 1;
        }
        for (; n > 0; n--) {
            sp20.vx = D_800EC2A0_player.posX + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x7F) - 0x3F;
            sp20.vy = D_800EC2A0_player.posY - (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x7F);
            sp20.vz = D_800EC2A0_player.posZ + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x7F) - 0x3F;
            Effect_Spawn_80069918(0x11, &sp20);
        }
        D_800BAE38_waterFx.unk1--;
    }
    if (D_800BAE38_waterFx.unk3 != 0) {
        flag2 = (D_800EC2A0_player.moveX != 0) | (D_800EC2A0_player.moveZ != 0);
        if (D_800EC2A0_player.posY - 0x100 < D_800EC2A0_player.waterY && D_800EC2A0_player.waterY < D_800EC2A0_player.posY - 0x40) {
            if ((D_800EC2A0_player.stateFlags & 0xF0) == 0x40 && D_800EC2A0_player.moveY < 0 && D_800BAE38_waterFx.unk1 == 0 &&
                D_800EC2A0_player.posY - D_800EC2A0_player.waterY < 0xC8) {
                Player_SplashOut_8006B9B0();
            }
            if (!(D_800EC410_game.frame & 1)) {
                func_800A3820(&sp30, 0, 8);
                sp30.vx = D_800EC2A0_player.posX;
                sp30.vy = D_800EC2A0_player.waterY;
                sp30.vz = D_800EC2A0_player.posZ;
                sp28 = sp30;
                Effect_SpawnRipple_8006EF68(&sp28);
                rnd = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = rnd;
                if (((rnd >> 8) & 3) == 0) {
                    Effect_SpawnRings_800702E4(&sp28, D_800B1E04, 1, 0, 0);
                }
                if (flag2 || D_800BAE38_waterFx.unk0) {
                    Effect_Spawn_80069918(0x14, D_800B4E40_playerFootPoint);
                }
            }
        }
        if (D_800EC2A0_player.posY - 0x80 < D_800EC2A0_player.waterY) {
            rnd = D_800AE9D2_rand2 * 5 + 1;
            D_800AE9D2_rand2 = rnd;
            if (((rnd >> 8) & 0x1F) == 0) {
                sp28.vx = D_800EC2A0_player.posX;
                sp28.vy = D_800BAE3C;
                sp28.vz = D_800EC2A0_player.posZ;
                Effect_SpawnRings_800702E4(&sp28, D_800B1E04, 1, 0, 0);
            }
        }
        if (D_800EC2A0_player.waterY < D_800EC2A0_player.posY - 0x80) {
            if (flag2 || D_800BAE38_waterFx.unk0) {
                Effect_Spawn_80069918(0x14, D_800B4E40_playerFootPoint);
            }
        }
    }
}
