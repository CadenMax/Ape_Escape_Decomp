#include "ctx.h"
#include "tvtowerboss.h"

s32 TVTower_Boss_NearTarget_80140794(TVBossActor *self, s32 radius) {
    s32 dx;
    s32 dy;
    s32 dz;

    dx = self->target.vx - self->posX;
    dy = self->target.vy - self->posY;
    dz = self->target.vz - self->posZ;
    return ((dx * dx) + (dy * dy) + (dz * dz)) < (radius * radius);
}
