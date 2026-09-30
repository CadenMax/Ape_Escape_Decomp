#include "ctx.h"

// // Height overlap for the Collision_Shape* handlers: (mover y, mover height, shape y, shape height); true when sample heights of one span fall inside the other
s32 Collision_OverlapsHeight_800504B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 - 0x60 > arg2 - arg3 && arg0 - 0x60 < arg2) {
        return 1;
    }
    if (arg1 < 0x60) {
        return 0;
    }
    if (arg0 - arg1 / 2 > arg2 - arg3 && arg0 - arg1 / 2 < arg2) {
        return 1;
    }
    if (arg0 - arg1 > arg2 - arg3 && arg0 - arg1 < arg2) {
        return 1;
    }
    if (arg0 - 0x60 > arg2 - arg3 && arg0 - arg1 < arg2 - arg3) {
        return 1;
    }
    if (arg0 - 0x60 > arg2 - arg3 / 2 && arg0 - arg1 < arg2 - arg3 / 2) {
        return 1;
    }
    if (arg0 - 0x60 > arg2 && arg0 - arg1 < arg2) {
        return 1;
    }
    return 0;
}
