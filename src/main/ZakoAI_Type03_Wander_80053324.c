#include "ctx.h"
#include "zako.h"

extern void Zako_Wander_80055DE0(Zako *arg0, s32 arg1, s32 arg2);
extern s16 Zako_WalkOnGround_80056364(Zako *arg0, s32 arg1);
extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);

// ZakoAI type 0x03 state 1: wander (func_80055DE0); turn back at a ledge
void ZakoAI_Type03_Wander_80053324(Zako *arg0) {
    s32 x, y;

    Zako_Wander_80055DE0(arg0, 8, 0);
    if (Zako_WalkOnGround_80056364(arg0, 0x40) == 0) {
        x = arg0->velX;
        y = arg0->velZ;
        arg0->velX = -x;
        arg0->velZ = -y;
        Obj_TurnToward_8005687C(arg0, arg0->velX, -y, 0, arg0->turnSpeed);
    }
}
