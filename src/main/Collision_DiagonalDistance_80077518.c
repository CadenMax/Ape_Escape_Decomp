#include "ctx.h"

extern s32 func_800303E0(s32);

s32 Collision_DiagonalDistance_80077518(s32 arg0, VECTOR *arg1, SVECTOR *arg2, VECTOR *arg3) {
    s32 sign;
    s32 dx;
    s32 dz;

    sign = -1;
    switch (arg0 & 0xF00) {
    case 0x000:
        arg3->vx = ((arg2->vx + arg2->vz) - (arg1->vz - arg1->vx)) / 2;
        arg3->vz = ((arg2->vx + arg2->vz) + (arg1->vz - arg1->vx)) / 2;
        if (arg1->vz < ((-arg1->vx + arg2->vx) + arg2->vz)) {
            sign = 1;
        }
        break;
    case 0x400:
        arg3->vx = ((arg1->vx + arg1->vz) - (arg2->vz - arg2->vx)) / 2;
        arg3->vz = ((arg1->vx + arg1->vz) + (arg2->vz - arg2->vx)) / 2;
        if (((arg1->vx + arg2->vz) - arg2->vx) < arg1->vz) {
            sign = 1;
        }
        break;
    case 0x800:
        arg3->vx = ((arg2->vx + arg2->vz) - (arg1->vz - arg1->vx)) / 2;
        arg3->vz = ((arg2->vx + arg2->vz) + (arg1->vz - arg1->vx)) / 2;
        if (((-arg1->vx + arg2->vx) + arg2->vz) < arg1->vz) {
            sign = 1;
        }
        break;
    case 0xC00:
        arg3->vx = ((arg1->vx + arg1->vz) - (arg2->vz - arg2->vx)) / 2;
        arg3->vz = ((arg1->vx + arg1->vz) + (arg2->vz - arg2->vx)) / 2;
        if (arg1->vz < ((arg1->vx + arg2->vz) - arg2->vx)) {
            sign = 1;
        }
        break;
    }
    dx = arg1->vx - arg3->vx;
    dz = arg1->vz - arg3->vz;
    return sign * func_800303E0((dx * dx) + (dz * dz));
}
