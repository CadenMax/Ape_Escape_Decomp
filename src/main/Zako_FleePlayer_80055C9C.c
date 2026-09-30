#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);
extern void Zako_SetForwardVel_80056220(Zako *arg0, s16 arg1);
extern s32 Zako_IsOutsideArea_80055390(Zako *arg0, s32 arg1);
extern void Zako_MoveTowardHome_80055694(Zako *a0, s32 a1, s32 a2);

s32 Zako_FleePlayer_80055C9C(Zako *arg0, s16 arg1) {
    Obj_TurnToward_8005687C(arg0, arg0->posX - D_800EC2A0_player.posX, arg0->posZ - D_800EC2A0_player.posZ, 0, arg0->turnSpeed);
    Zako_SetForwardVel_80056220(arg0, arg1);
    if (Zako_IsOutsideArea_80055390(arg0, 0) != 0) {
        Zako_MoveTowardHome_80055694(arg0, arg1, 0);
        return 0;
    }
    return 1;
}
