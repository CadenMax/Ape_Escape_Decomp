#include "ctx.h"

// Psy-Q LIBETC intr.obj internal, same code as main's mini1/mini2 LIBETC_INTR_DMA_278: clears n words.
void func_80111A40(s32 *dst, s32 n) {
    s32 *p;
    s32 left;

    p = dst;
    left = n - 1;
    if (n != 0) {
        do {
            *p = 0;
            left -= 1;
            p += 1;
        } while (left != -1);
    }
}
