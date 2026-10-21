#include "ctx.h"

#define gte_ReadLzcr( r0 ) __asm__ volatile ( \
        "mfc2   %0, $31"                      \
        : "=r"( r0 ) )

s32 Math_Sqrt_800465A4(s32 x) {
    s32 root, rem, n, i, t;

    if (x <= 0) return 0;
    gte_ldlzc(x);
    root = 0;
    rem = root;
    gte_ReadLzcr(n);
    i = 1;
    n = (33 - n) >> i;
    for (; i <= n + 1; i++) {
        root <<= 1;
        { s32 b = (x >> ((n - i) << 1)) & 3; rem = (rem << 2) + b; }
        t = (root << 1) + 1;
        if (rem >= t) { rem -= t; root++; }
    }

    return (root >> 1) + (root & 1);
}
