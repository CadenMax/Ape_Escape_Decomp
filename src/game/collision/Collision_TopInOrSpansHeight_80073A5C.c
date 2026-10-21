#include "ctx.h"

// Vertical-range test; Collision_PushOut uses it to choose between pushing along y (o->vy += res->r3) and along x/z (the acc[0]/acc[2] accumulators).
s32 Collision_TopInOrSpansHeight_80073A5C(s16 y, s16 height, s16 objY, s16 objSizeY) {
    if (y - height < objY && objY - objSizeY < y - height) {
        if (objY - objSizeY < y) {
            return 1;
        }
    } else if (y - height < objY - objSizeY) {
        if (objY < y) {
            return 1;
        }
    }

    return 0;
}
