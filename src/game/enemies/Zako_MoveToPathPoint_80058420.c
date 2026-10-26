#include "ctx.h"
#include "zako.h"

extern s16 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);

s16 Zako_MoveToPathPoint_80058420(Zako *z, u8 point, s8 use3D, s16 speed) {
    SVECTOR *p;

    p = &((SVECTOR *)z->path)[point];

    if (use3D == 1) {
        return Zako_MoveToPoint_80055738(z, p->vx, p->vy, p->vz, speed);
    }

    return Zako_MoveToPoint_80055738(z, p->vx, z->posY, p->vz, speed);
}
