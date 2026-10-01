#include "ctx.h"
#include "zako.h"

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

extern void func_800A3820(void *, s32, s32);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s16);

s16 Zako_MoveToPoint_80055738(Zako *z, s16 x, s16 y, s16 zPos, s32 speed) {
    Vec8 d;
    Vec8 tmp;

    func_800A3820(&tmp, 0, 8);
    tmp.unk0 = x - z->posX;
    tmp.unk2 = y - z->posY;
    tmp.unk4 = zPos - z->posZ;
    d = tmp;
    if (((d.unk0 * d.unk0) + (d.unk2 * d.unk2) + (d.unk4 * d.unk4)) < (speed * speed)) {
        z->velX = d.unk0;
        z->velY = d.unk2;
        z->velZ = d.unk4;
        if ((d.unk0 != 0) || (d.unk4 != 0)) {
            Obj_TurnToward_8005687C(z, d.unk0, d.unk4, 0, z->turnSpeed);
        }
        return 1;
    }
    Zako_SetMoveDir_80055544(z, &d.unk0, speed, 0);
    return 0;
}
