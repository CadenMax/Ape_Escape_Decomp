#include "ctx.h"

u8 *MonkeyBook_NthString_80136A88(u8 *p, s32 n) {
    s32 i;

    i = 0;

    if (n > 0) {
        do {
            if (*p == 0) {
                i++;
            }

            p++;
        } while (i < n);
    }

    return p;
}
