#include "ctx.h"

/* n-th string (0-based) of a list of NUL-terminated strings stored back to back. */
u8 *Briefing_NthString_801361D8(u8 *p, s32 n) {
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
