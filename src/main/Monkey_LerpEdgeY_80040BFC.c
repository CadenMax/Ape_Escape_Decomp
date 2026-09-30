#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern int abs(int);

s32 Monkey_LerpEdgeY_80040BFC(VECTOR *arg0, VECTOR *arg1) {
    s32 x0 = arg0->vx;
    s32 x1 = arg1->vx;
    s32 z0 = arg0->vz;
    s32 z1 = arg1->vz;
    s32 y0 = arg0->vy;
    s32 y1 = arg1->vy;
    s32 dx = x0 - x1;
    s32 dz = z0 - z1;

    if (((dx == 0) && (dz == 0)) || (D_800B4DC8_curMonkey->action == 9)) {
        return D_800B4DC8_curMonkey->posY;
    }
    if (abs(dx) < abs(dz)) {
        return y1 + (((y0 - y1) * (D_800B4DC8_curMonkey->posZ - z1)) / dz);
    }
    return y1 + (((y0 - y1) * (D_800B4DC8_curMonkey->posX - x1)) / dx);
}
