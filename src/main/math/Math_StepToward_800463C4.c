#include "ctx.h"

s32 Math_StepToward_800463C4(s32 target, s32 cur, s32 step) {
    s32 diff = target - cur;

    if (diff == 0) {
        return target;
    }
    if (diff >= step) {
        return target - step;
    }
    if (diff <= -step) {
        return target + step;
    }
    return cur;
}
