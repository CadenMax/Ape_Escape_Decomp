#include "ctx.h"
#include "player.h"
#include "zako.h"

extern void Obj_TurnToward_8005687C(Zako *z, s16 dx, s16 dz, s16 offset, s16 maxStep);
extern void Zako_SetForwardVel_80056220(Zako *arg0, s16 arg1);

void Zako_ChasePlayer_80055C20(Zako *z, s16 speed) {
    Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, z->turnSpeed);
    Zako_SetForwardVel_80056220(z, speed);
}
