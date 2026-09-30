#include "ctx.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern void Gimmick_MoveWithRiders_80094CF0(s16 arg0, s16 arg1, s16 arg2, s16 arg3);

s32 Gimmick_CarryLinked_80094C4C(s16 arg0, Vec3s16 *arg1, Vec3s16 *arg2) {
    if (arg0 < 0) {
        return 0;
    }
    Gimmick_MoveWithRiders_80094CF0(arg0, arg1->x - arg2->x, arg1->y - arg2->y, arg1->z - arg2->z);
    arg2->x = arg1->x;
    arg2->y = arg1->y;
    arg2->z = arg1->z;
    return 0;
}
