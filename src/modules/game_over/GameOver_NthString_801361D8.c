#include "ctx.h"

u8 *GameOver_NthString_801361D8(u8 *strs, s32 n) {
    s32 var_v0;
    s32 count;
    u8 *p;

    p = strs;
    count = 0;

    if (n > 0) {
        do {
            if (*p == 0) {
                count += 1;
            }

            var_v0 = count < n;
            p += 1;
        } while (var_v0 != 0);
    }

    return p;
}
