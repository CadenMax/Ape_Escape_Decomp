#include "ctx.h"

u8 *NewGadget_NthString_801361D8(u8 *p, s32 n) {
    s32 i;
    s32 t;

    i = 0;

    if (n > 0) {
        do {
            if (*p == 0) {
                i++;
            }

            t = i < n;
            p++;
        } while (t != 0);
    }

    return p;
}
