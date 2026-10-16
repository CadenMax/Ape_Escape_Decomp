#include "ctx.h"
#include "effect.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern WaterFx D_800BAE38_playerFx;
extern u16 D_800BAE3C_waterFxSurfaceY;

extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void Player_SplashOut_8006B9B0(void) {
    SVECTOR pos;
    s32 speed;
    s32 se;

    pos.vx = D_800EC2A0_player.posX;
    pos.vy = D_800BAE3C_waterFxSurfaceY;
    pos.vz = D_800EC2A0_player.posZ;
    Effect_Spawn_80069918(0x101, &pos);
    speed = D_800EC2A0_player.moveY;
    if (speed < 0) {
        speed = -speed;
    }
    se = 0x74;
    if ((speed >= 0x11) && ((D_800EC2A0_player.groundY - D_800EC2A0_player.posY) < 0xC0)) {
        se = 0x9D;
    }
    Sound_PlaySE_800878D0(se);
    D_800BAE38_playerFx.dripTimer = 0x34;
    D_800BAE38_playerFx.splashTimer = 0;
}
