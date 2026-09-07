#include "ctx.h"

u8 *func_801361D8(u8 *s, s32 n) {
    s32 i = 0;

    if (n > 0) {
        do {
            if (*s == 0) {
                i++;
            }
            s++;
        } while (i < n);
    }
    return s;
}
