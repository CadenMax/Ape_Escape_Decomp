#include "ctx.h"

extern s32 func_800303E0(s32);

s32 Collision_DiagonalDistance_80077518(s32 flags, VECTOR *pos, SVECTOR *origin, VECTOR *foot) {
    s32 sign;
    s32 dx;
    s32 dz;

    sign = -1;
    switch (flags & 0xF00) {
    case 0x000:
        foot->vx = ((origin->vx + origin->vz) - (pos->vz - pos->vx)) / 2;
        foot->vz = ((origin->vx + origin->vz) + (pos->vz - pos->vx)) / 2;
        if (pos->vz < ((-pos->vx + origin->vx) + origin->vz)) {
            sign = 1;
        }
        break;
    case 0x400:
        foot->vx = ((pos->vx + pos->vz) - (origin->vz - origin->vx)) / 2;
        foot->vz = ((pos->vx + pos->vz) + (origin->vz - origin->vx)) / 2;
        if (((pos->vx + origin->vz) - origin->vx) < pos->vz) {
            sign = 1;
        }
        break;
    case 0x800:
        foot->vx = ((origin->vx + origin->vz) - (pos->vz - pos->vx)) / 2;
        foot->vz = ((origin->vx + origin->vz) + (pos->vz - pos->vx)) / 2;
        if (((-pos->vx + origin->vx) + origin->vz) < pos->vz) {
            sign = 1;
        }
        break;
    case 0xC00:
        foot->vx = ((pos->vx + pos->vz) - (origin->vz - origin->vx)) / 2;
        foot->vz = ((pos->vx + pos->vz) + (origin->vz - origin->vx)) / 2;
        if (pos->vz < ((pos->vx + origin->vz) - origin->vx)) {
            sign = 1;
        }
        break;
    }
    dx = pos->vx - foot->vx;
    dz = pos->vz - foot->vz;
    return sign * func_800303E0((dx * dx) + (dz * dz));
}
