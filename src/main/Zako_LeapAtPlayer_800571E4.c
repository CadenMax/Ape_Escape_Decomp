#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);
extern s32 func_8002FB70(s16 arg0);
extern s32 func_8002FC40(s16 arg0);

void Zako_LeapAtPlayer_800571E4(Zako *z) {
    s16 angle;
    s32 hspeed;
    s32 speed;

    angle = (Math_AngleXZ_80046360(D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ) + 0x1000) % 0x1000;
    z->heading = angle;
    z->dir.vx = func_8002FC40(angle);
    z->dir.vz = func_8002FB70(z->heading);
    speed = 50;
    z->velY = -((func_8002FB70(0x238) * speed * 2) >> 12);
    hspeed = (func_8002FC40(0x238) * speed * 2) >> 12;
    z->flags.w = (z->flags.w & ~0x20) | 0x400;
    z->velX = (z->dir.vx * hspeed) >> 12;
    z->velZ = (z->dir.vz * hspeed) >> 12;
}
