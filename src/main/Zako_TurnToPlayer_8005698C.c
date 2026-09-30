#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);

void Zako_TurnToPlayer_8005698C(Zako *arg0) {
    Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - (s16)arg0->posX, D_800EC2A0_player.posZ - (s16)arg0->posZ, 0, arg0->turnSpeed);
}
