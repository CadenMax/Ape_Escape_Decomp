#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);

void Zako_TurnToPlayer_8005698C(Zako *z) {
    Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - (s16)z->posX, D_800EC2A0_player.posZ - (s16)z->posZ, 0, z->turnSpeed);
}
