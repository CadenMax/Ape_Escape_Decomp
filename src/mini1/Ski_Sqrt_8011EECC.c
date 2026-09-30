#include "ctx.h"

extern s32 D_8013902C[];

s32 Ski_Sqrt_8011EECC(s32 arg0) {
    s32 *ptr;
    s32 acc;
    s32 delta;
    s32 val;
    s32 res;
    s32 step;
    s32 i;
    s32 hi;

    i = 12;
    if (arg0 < 0) {
        arg0 = -arg0;
    }
    step = 0x1000;
    val = D_8013902C[12];
    res = 1;
    acc = 1;
    ptr = &D_8013902C[12];
    delta = 0x2000 - val;

    while (1) {
        if (acc >= arg0) {
            i--;
            if (arg0 == acc) {
                break;
            }
            ptr--;
            if (i < 0) {
                break;
            }
            res -= step;
            step >>= 1;
            val = *ptr;
            acc -= delta;
            delta = res * (step + step) - val;
        }
        res += step;
        delta += val * 2;
        acc += delta;
    }

    delta = acc - delta;
    hi = acc - arg0;
    if (arg0 - delta < hi) {
        res -= step;
    }
    return res;
}
