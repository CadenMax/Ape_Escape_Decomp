#include "ctx.h"
#include "zako.h"

extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);
extern void Zako_SetForwardVel_80056220(Zako *arg0, s16 arg1);

s32 Zako_WalkToXZ_80055AC0(Zako *z, s32 targetX, s32 targetZ, s32 step) {
    s16 dx;
    s16 dz;

    dx = targetX - z->posX;
    dz = targetZ - z->posZ;
    Obj_TurnToward_8005687C(z, dx, dz, 0, z->turnSpeed);

    if (((dx * dx) + (dz * dz)) < (step * step)) {
        z->velX = dx;
        z->velZ = dz;

        if ((dx != 0) || (dz != 0)) {
            if (z->turnLeft < 3) {
                z->turnLeft = 0;
            }
        }

        return 1;
    }

    Zako_SetForwardVel_80056220(z, step);
    return 0;
}
