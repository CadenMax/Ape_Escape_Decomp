#include "ctx.h"

extern int abs(int);

// returns |arg0| < arg2 && |arg1| < arg2 (square XZ test)
s32 Math_InSquareXZ_80056E9C(s32 arg0, s32 arg1, s32 arg2) {
    s32 ret;

    if (arg0 < 0) {
        arg0 = -arg0;
    }
    ret = 0;
    arg0 = arg0 < arg2;
    if (arg0) {
        ret = abs(arg1) < arg2;
    }
    return ret;
}
