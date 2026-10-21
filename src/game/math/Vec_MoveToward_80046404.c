#include "ctx.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);

void Vec_MoveToward_80046404(Vec3s16 *pos, Vec3s16 *target, s32 step) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 len;

    dx = target->x - pos->x;
    dy = target->y - pos->y;
    dz = target->z - pos->z;
    len = Vec_Length_80046638(dx, dy, dz);
    if (step >= len) {
        pos->x = target->x;
        pos->y = target->y;
        pos->z = target->z;
        return;
    }

    pos->x += (dx * step) / len;
    pos->y += (dy * step) / len;
    pos->z += (dz * step) / len;
}
