#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);
extern s32 func_8002FB70(s16 arg0);
extern s32 func_8002FC40(s16 arg0);

void Zako_LeapAtPlayer_800571E4(Zako *arg0) {
    s16 angle;
    s32 temp;
    s32 speed;

    angle = (Math_AngleXZ_80046360(D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ) + 0x1000) % 0x1000;
    arg0->heading = angle;
    arg0->dir.vx = func_8002FC40(angle);
    arg0->dir.vz = func_8002FB70(arg0->heading);
    speed = 50;
    arg0->velY = -((func_8002FB70(0x238) * speed * 2) >> 12);
    temp = (func_8002FC40(0x238) * speed * 2) >> 12;
    arg0->flags.w = (arg0->flags.w & ~0x20) | 0x400;
    arg0->velX = (arg0->dir.vx * temp) >> 12;
    arg0->velZ = (arg0->dir.vz * temp) >> 12;
}
