#include "ctx.h"
#include "player.h"
#include "zako.h"

extern void Obj_TurnToward_8005687C(Zako *z, s16 dx, s16 dz, s16 offset, s16 maxStep);

void Zako_TurnToPlayer_8005698C(Zako *z) {
    Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, z->turnSpeed);
}
