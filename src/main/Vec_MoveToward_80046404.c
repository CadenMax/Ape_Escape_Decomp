#include "ctx.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);

void Vec_MoveToward_80046404(Vec3s16 *arg0, Vec3s16 *arg1, s32 arg2) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 len;

    dx = arg1->x - arg0->x;
    dy = arg1->y - arg0->y;
    dz = arg1->z - arg0->z;
    len = Vec_Length_80046638(dx, dy, dz);
    if (arg2 >= len) {
        arg0->x = arg1->x;
        arg0->y = arg1->y;
        arg0->z = arg1->z;
        return;
    }
    arg0->x += (dx * arg2) / len;
    arg0->y += (dy * arg2) / len;
    arg0->z += (dz * arg2) / len;
}
