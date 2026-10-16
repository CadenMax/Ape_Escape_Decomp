#include "ctx.h"
#include "effect.h"
#include "player.h"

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

extern void Room_AreaAt_80079858(s32, s32, s32);
extern void memset(void *, s32, s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Sound_PlaySE_800878D0(s32);

void Player_SplashIn_8006B8A8(void) {
    UnkStruct1F8003D4 *p = (UnkStruct1F8003D4 *)0x1F8003D4;
    Vec8 pos;
    Vec8 tmp;
    s16 temp;

    if (D_800BAE38_playerEffect.splashTimer == 0) {
        Room_AreaAt_80079858(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
        temp = p->y - p->sizeY;
        D_800BAE38_playerEffect.surfaceY = temp;
        D_800B4E50_waterSurfaceY = temp;
        memset(&tmp, 0, 8);
        tmp.vx = D_800EC2A0_player.posX;
        tmp.vy = D_800BAE38_playerEffect.surfaceY;
        tmp.vz = D_800EC2A0_player.posZ;
        pos = tmp;
        Effect_Spawn_80069918(0x100, &pos);
        Sound_PlaySE_800878D0(0x72);
        D_800BAE38_playerEffect.dripTimer = 0;
        D_800BAE38_playerEffect.splashTimer = D_800EC2A0_player.moveY / 2;
        if (D_800BAE38_playerEffect.splashTimer >= 0x15) {
            D_800BAE38_playerEffect.splashTimer = 0x14;
        }
    }
}
