#include "ctx.h"

extern s32 func_800145F0(void);

s32 Math_Angle_800349D4(s32 arg0, s32 arg1) {
    s32 var_v0;

    if (arg1 == 0) {
        if (arg0 > 0) {
            return 0x400;
        }
        return 0xC00;
    }
    var_v0 = func_800145F0();
    if (var_v0 < 0) {
        var_v0 += 0x1000;
    }
    return var_v0;
}
