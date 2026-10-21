#include "ctx.h"

s32 Cutscene_CountLineBreaks_8013AD74(u8 *str) {
    s32 n;
    u8 *p;
    u8 c;

    n = 0;
    p = str + 1;

    if (*str != 0) {
        do {
            c = *p;
            if (c == 0xD) {
                n += 1;
            }

            p += 1;
        } while (c != 0);
    }

    return n;
}
