#include "ctx.h"
#include "zako.h"

extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);
extern void func_80056220(Zako *arg0, s16 arg1);

s32 func_80055AC0(Zako *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 dx;
    s16 dy;

    dx = arg1 - arg0->posX;
    dy = arg2 - arg0->posZ;
    Obj_TurnToward_8005687C(arg0, dx, dy, 0, arg0->turnSpeed);
    if (((dx * dx) + (dy * dy)) < (arg3 * arg3)) {
        arg0->velX = dx;
        arg0->velZ = dy;
        if ((dx != 0) || (dy != 0)) {
            if (arg0->turnLeft < 3) {
                arg0->turnLeft = 0;
            }
        }
        return 1;
    }
    func_80056220(arg0, arg3);
    return 0;
}
