#include "ctx.h"

extern s32 func_800145F0(s32, s32);

// Heading angle (0..0xFFF) of direction (arg0, arg1) via func_800145F0; 0x800
// (straight back) when arg1 is 0 and arg0 negative.
s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1) {
    s32 ret;

    if (arg1 != 0) {
        ret = func_800145F0(arg1, arg0);
    } else {
        ret = (arg0 >> 31) & 0x800;
    }
    return ret;
}
