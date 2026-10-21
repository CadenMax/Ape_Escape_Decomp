#include "ctx.h"

void GalaxyMonkey_CopyWords_8013A7A0(s32 *dst, s32 *src, s32 size) {
    s32 *d;
    s32 *s;
    s32 words;
    s32 w;
    s32 i;

    d = dst;
    s = src;
    words = (s32) (size + 3) >> 2;
    i = 0;

    if (words > 0) {
        do {
            w = *s;
            s += 1;
            i += 1;
            *d = w;
            d += 1;
        } while (i < words);
    }
}
