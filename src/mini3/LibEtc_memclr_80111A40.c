#include "ctx.h"

// Psy-Q LIBETC intr_vb.obj static at startIntrVSync+0xF0, same code as main's LIBETC_INTR_VB_F0 (LIBETC_INTR_DMA_278 in the next module is identical code): clears n words, probably the static memclr.
void LibEtc_memclr_80111A40(s32 *dst, s32 n) {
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
