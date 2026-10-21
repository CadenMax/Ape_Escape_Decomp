#include "ctx.h"
#include "zako.h"

extern void Zako_Wander_80055DE0(Zako *arg0, s32 arg1, s32 arg2);
extern s16 Zako_WalkOnGround_80056364(Zako *arg0, s32 arg1);
extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);

// ZakoAI types 0x03/0x0E/0x49 state 1: wander (Zako_Wander_80055DE0); turn back when the ground ahead rises more than 0x40 (Zako_WalkOnGround fails)
void ZakoAI_Type03_0E_49_Wander_80053324(Zako *z) {
    s32 vx, vz;

    Zako_Wander_80055DE0(z, 8, 0);

    if (Zako_WalkOnGround_80056364(z, 0x40) == 0) {
        vx = z->velX;
        vz = z->velZ;
        z->velX = -vx;
        z->velZ = -vz;
        Obj_TurnToward_8005687C(z, z->velX, -vz, 0, z->turnSpeed);
    }
}
