#include "ctx.h"

s32 func_80073A5C(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    if (arg0 - arg1 < arg2 && arg2 - arg3 < arg0 - arg1) {
        if (arg2 - arg3 < arg0) {
            return 1;
        }
    } else if (arg0 - arg1 < arg2 - arg3) {
        if (arg2 < arg0) {
            return 1;
        }
    }
    return 0;
}
