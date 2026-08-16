#include "ctx.h"

s32 func_8008B078(s16 arg0, s16 arg1) {
    s32 x;
    s32 q;

    q = (arg1 << 12) / arg0;
    if (arg0 > 0) {
        x = arg1 - 1;
        if (x < 0) {
            x += arg0;
        }
    } else if (arg0 < 0) {
        x = arg1 + 1;
        if (x > arg0) {
            x -= arg0;
        }
    }
    x = (x << 12) / arg0;
    if (arg0 < 0) {
        x = -x;
        q = -q;
    }
    return q - x;
}
