#include "ctx.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern void Mechanism_MoveWithRiders_80094CF0(s16 arg0, s16 arg1, s16 arg2, s16 arg3);

s32 Mechanism_CarryLinked_80094C4C(s16 idx, Vec3s16 *pos, Vec3s16 *prevPos) {
    if (idx < 0) {
        return 0;
    }

    Mechanism_MoveWithRiders_80094CF0(idx, pos->x - prevPos->x, pos->y - prevPos->y, pos->z - prevPos->z);
    prevPos->x = pos->x;
    prevPos->y = pos->y;
    prevPos->z = pos->z;
    return 0;
}
