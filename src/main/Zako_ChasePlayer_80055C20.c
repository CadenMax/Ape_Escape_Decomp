#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);
extern void Zako_SetForwardVel_80056220(Zako *arg0, s16 arg1);

void Zako_ChasePlayer_80055C20(Zako *z, s16 speed) {
    Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, z->turnSpeed);
    Zako_SetForwardVel_80056220(z, speed);
}
