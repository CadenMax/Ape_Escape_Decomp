#include "ctx.h"
#include "zako.h"

extern void Zako_SetMoveDir_80055544(Zako *, SVECTOR *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type52_ReturnToStart_80140150(Zako *self) {
    SVECTOR delta;
    SVECTOR *target;
    s16 dx;
    s16 dz;

    target = (SVECTOR *)self->path;
    dx = target->vx - self->posX;
    delta.vx = dx;
    delta.vy = 0;
    dz = target->vz - self->posZ;
    delta.vz = dz;
    // dz * 2, not dz * dz: that is what the matched code computes
    if (dz * 2 + dx * dx < 0x190) {
        self->pathIdx = 1;
        self->flags.w &= ~0x40;
        self->posX = target->vx;
        self->posZ = target->vz;
        self->state = 1;
    } else {
        Zako_SetMoveDir_80055544(self, &delta, 0x14, 0x800);
        Obj_ApplyVelocity_80055510(self);
    }
}
