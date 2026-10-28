#include "ctx.h"
#include "ski.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s32 D_8013902C_sqrtTable[] = {
    1, 4, 16, 64, 256, 1024, 4096, 16384, 65536, 262144, 1048576, 4194304, 16777216, 67108864, 268435456,
    1073741824,
};

s32 Ski_Sqrt_8011EECC(s32 n) {
    s32 *ptr;
    s32 acc;
    s32 delta;
    s32 val;
    s32 res;
    s32 step;
    s32 i;
    s32 hi;

    i = 12;

    if (n < 0) {
        n = -n;
    }

    step = 0x1000;
    val = D_8013902C_sqrtTable[12];
    res = 1;
    acc = 1;
    ptr = &D_8013902C_sqrtTable[12];
    delta = 0x2000 - val;

    while (1) {
        if (acc >= n) {
            i--;

            if (n == acc) {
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
    hi = acc - n;
    if (n - delta < hi) {
        res -= step;
    }

    return res;
}
