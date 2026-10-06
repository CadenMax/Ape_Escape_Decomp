#include "ctx.h"
#include "zako.h"

extern void VectorNormalSS(s16 *);
extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);

void Zako_SetMoveDir_80055544(Zako *z, s16 *dir, s32 speed, s16 turnFlag) {
    VectorNormalSS(dir);
    z->velX = (dir[0] * speed) >> 12;
    z->velY = (dir[1] * speed) >> 12;
    z->velZ = (dir[2] * speed) >> 12;
    Obj_TurnToward_8005687C(z, dir[0], dir[2], turnFlag, z->turnSpeed);
}
