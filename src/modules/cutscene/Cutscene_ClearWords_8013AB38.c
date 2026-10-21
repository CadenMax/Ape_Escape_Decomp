#include "ctx.h"

void Cutscene_ClearWords_8013AB38(s32 *dst, s32 size) {
    s32 *p;
    s32 n;
    s32 i;

    p = dst;
    n = size >> 2;
    i = 0;

    if (n > 0) {
        do {
            *p = 0;
            i += 1;
            p += 1;
        } while (i < n);
    }
}
