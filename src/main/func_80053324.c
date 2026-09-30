#include "ctx.h"
#include "zako.h"

extern void func_80055DE0(Zako *arg0, s32 arg1, s32 arg2);
extern s16 func_80056364(Zako *arg0, s32 arg1);
extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);

void func_80053324(Zako *arg0) {
    s32 x, y;

    func_80055DE0(arg0, 8, 0);
    if (func_80056364(arg0, 0x40) == 0) {
        x = arg0->velX;
        y = arg0->velZ;
        arg0->velX = -x;
        arg0->velZ = -y;
        Obj_TurnToward_8005687C(arg0, arg0->velX, -y, 0, arg0->turnSpeed);
    }
}
