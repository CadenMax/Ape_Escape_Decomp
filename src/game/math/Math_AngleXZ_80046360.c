#include "ctx.h"

extern s32 ratan2(s32, s32);

// Angle of direction (dx, dz) via ratan2(dz, dx), -0x800..0x800 (0x1000 = full
// turn, not normalised); when dz is 0: 0 for dx >= 0, 0x800 for dx < 0.
s32 Math_AngleXZ_80046360(s32 dx, s32 dz) {
    s32 ret;

    if (dz != 0) {
        ret = ratan2(dz, dx);
    } else {
        ret = (dx >> 31) & 0x800;
    }

    return ret;
}
