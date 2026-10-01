#include "ctx.h"

extern s32 func_800145F0(void);

s32 Math_Angle_800349D4(s32 x, s32 z) {
    s32 angle;

    if (z == 0) {
        if (x > 0) {
            return 0x400;
        }
        return 0xC00;
    }
    angle = func_800145F0();
    if (angle < 0) {
        angle += 0x1000;
    }
    return angle;
}
