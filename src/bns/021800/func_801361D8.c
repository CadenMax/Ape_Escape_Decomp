#include "ctx.h"

u8 *func_801361D8(u8 *p, s32 n) {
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
