#include "ctx.h"
extern u16 D_801384A0_glyphColor;
void Boot_ExpandGlyph_801381D0(u16 *dst, u8 *bits, u32 range, s32 n) {
    s32 i, j;
    s32 hi = range & 0xFFFF;
    s32 lo = range >> 16;

    for (i = 0; i < n; i++, bits++) {
        u16 *p = &D_801384A0_glyphColor;

        for (j = hi; j >= lo; j--) {
            *dst++ = ((*bits >> j) & 1) ? *p : 0;
        }
    }
}
