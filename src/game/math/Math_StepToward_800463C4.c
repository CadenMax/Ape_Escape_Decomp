#include "ctx.h"

s32 Math_StepToward_800463C4(s32 cur, s32 target, s32 step) {
    s32 diff = cur - target;

    if (diff == 0) {
        return cur;
    }

    if (diff >= step) {
        return cur - step;
    }

    if (diff <= -step) {
        return cur + step;
    }

    return target;
}
