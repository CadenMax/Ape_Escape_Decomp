#include "ctx.h"
#include "zako.h"

extern void VectorNormalSS(s16 *);
extern void Obj_TurnToward_8005687C(Zako *z, s16 dx, s16 dz, s16 offset, s16 maxStep);

void Zako_SetMoveDir_80055544(Zako *z, s16 *dir, s32 speed, s16 headingOffset) {
    VectorNormalSS(dir);
    z->velX = (dir[0] * speed) >> 12;
    z->velY = (dir[1] * speed) >> 12;
    z->velZ = (dir[2] * speed) >> 12;
    Obj_TurnToward_8005687C(z, dir[0], dir[2], headingOffset, z->turnSpeed);
}
