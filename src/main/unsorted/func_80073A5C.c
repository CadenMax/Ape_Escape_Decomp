#include "ctx.h"

// Vertical-range test used by Collision_PushOut to decide whether a room-object push is a step up (adds to vy) or a side push.
s32 func_80073A5C(s16 y, s16 height, s16 objY, s16 objSizeY) {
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
