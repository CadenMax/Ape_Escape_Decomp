#include "ctx.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern s16 D_8012D90C_sqrtOneMinusSqTable[];
extern s32 D_8012E314_powersOf4[];

s32 Boxing_TriangleLeg_80111C1C(s32 a, s32 b) {
    return (D_8012D90C_sqrtOneMinusSqTable[(b << 8) / a] * a) >> 8;
}

s32 Boxing_Sqrt_80111C74(s32 x) {
    s32 r;
    s32 s;
    s32 sq;
    s32 d;
    s32 t;
    s32 i;
    s32 *p;

    if (x < 0) {
        x = -x;
    }

    if (x == 0) {
        return 0;
    }

    i = 12;
    s = 0x1000;
    t = D_8012E314_powersOf4[12];
    r = 1;
    sq = 1;
    p = &D_8012E314_powersOf4[12];
    d = 0x2000 - t;

    while (1) {
        if (sq >= x) {
            if (x == sq) {
                break;
            }

            if (--i < 0) {
                break;
            }

            p--;
            r -= s;
            s >>= 1;
            sq -= d;
            t = *p;
            d = r * (s << 1) - t;
        }

        r += s;
        d += t << 1;
        sq += d;
    }

    d = sq - d;
    sq = sq - x;
    if (x - d < sq) {
        r -= s;
    }

    return r;
}
