#include "ctx.h"
#include "zako.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 unk6;
} Vec8;

extern void func_800A3820(void *, s32, s32);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s16);

s16 Zako_MoveToPoint_80055738(Zako *z, s16 x, s16 y, s16 zPos, s32 speed) {
    Vec8 d;
    Vec8 tmp;

    func_800A3820(&tmp, 0, 8);
    tmp.vx = x - z->posX;
    tmp.vy = y - z->posY;
    tmp.vz = zPos - z->posZ;
    d = tmp;
    if (((d.vx * d.vx) + (d.vy * d.vy) + (d.vz * d.vz)) < (speed * speed)) {
        z->velX = d.vx;
        z->velY = d.vy;
        z->velZ = d.vz;
        if ((d.vx != 0) || (d.vz != 0)) {
            Obj_TurnToward_8005687C(z, d.vx, d.vz, 0, z->turnSpeed);
        }
        return 1;
    }
    Zako_SetMoveDir_80055544(z, &d.vx, speed, 0);
    return 0;
}
