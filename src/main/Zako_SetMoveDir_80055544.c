#include "ctx.h"
#include "zako.h"

extern void func_80030200(s16 *);
extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);

void Zako_SetMoveDir_80055544(Zako *arg0, s16 *arg1, s32 arg2, s16 arg3) {
    func_80030200(arg1);
    arg0->velX = (arg1[0] * arg2) >> 12;
    arg0->velY = (arg1[1] * arg2) >> 12;
    arg0->velZ = (arg1[2] * arg2) >> 12;
    Obj_TurnToward_8005687C(arg0, arg1[0], arg1[2], arg3, arg0->turnSpeed);
}
