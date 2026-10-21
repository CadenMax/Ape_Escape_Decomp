#include "ctx.h"

extern int abs(int);

// returns |x| < half && |z| < half (square XZ test)
s32 Math_InSquareXZ_80056E9C(s32 x, s32 z, s32 half) {
    s32 ret;

    if (x < 0) {
        x = -x;
    }

    ret = 0;
    x = x < half;
    if (x) {
        ret = abs(z) < half;
    }

    return ret;
}
