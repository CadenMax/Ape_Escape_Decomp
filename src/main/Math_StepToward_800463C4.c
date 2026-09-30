#include "ctx.h"

s32 Math_StepToward_800463C4(s32 arg0, s32 arg1, s32 arg2) {
    s32 diff = arg0 - arg1;

    if (diff == 0) {
        return arg0;
    }
    if (diff >= arg2) {
        return arg0 - arg2;
    }
    if (diff <= -arg2) {
        return arg0 + arg2;
    }
    return arg1;
}
