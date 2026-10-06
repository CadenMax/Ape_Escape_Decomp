#include "ctx.h"

extern s32 ratan2(s32, s32);

// Heading angle (0..0xFFF) of direction (dx, dz) via ratan2; 0x800
// (straight back) when dz is 0 and dx negative.
s32 Math_AngleXZ_80046360(s32 dx, s32 dz) {
    s32 ret;

    if (dz != 0) {
        ret = ratan2(dz, dx);
    } else {
        ret = (dx >> 31) & 0x800;
    }
    return ret;
}
