#include "ctx.h"
#include "player.h"
#include "zako.h"

extern void Obj_TurnToward_8005687C(Zako *z, s16 dx, s16 dz, s16 offset, s16 maxStep);
extern void Zako_SetForwardVel_80056220(Zako *arg0, s16 arg1);
extern s32 Zako_IsOutsideArea_80055390(Zako *z, s16 margin);
extern void Zako_MoveTowardHome_80055694(Zako *a0, s32 a1, s32 a2);

s32 Zako_FleePlayer_80055C9C(Zako *z, s16 speed) {
    Obj_TurnToward_8005687C(z, z->posX - D_800EC2A0_player.posX, z->posZ - D_800EC2A0_player.posZ, 0, z->turnSpeed);
    Zako_SetForwardVel_80056220(z, speed);

    if (Zako_IsOutsideArea_80055390(z, 0) != 0) {
        Zako_MoveTowardHome_80055694(z, speed, 0);
        return 0;
    }

    return 1;
}
