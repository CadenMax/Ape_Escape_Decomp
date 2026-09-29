#include "ctx.h"

/* Returns the n-th string (0-based) of a list of NUL-terminated strings
 * stored back to back, e.g. D_801399C8_levelNames / D_80139B08_eraTitles. */
u8 *LevelSelect_NthString_801387D8(u8 *p, s32 n) {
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
