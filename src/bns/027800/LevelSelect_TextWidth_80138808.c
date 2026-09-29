#include "ctx.h"

extern u8 D_80139BD0_glyphWidths[];

/* Pixel width of a glyph string, using the same width table as DrawText. */
s32 LevelSelect_TextWidth_80138808(u8 *arg0) {
    s32 total;

    total = 0;
    if (*arg0 != 0) {
        do {
            total += D_80139BD0_glyphWidths[*arg0];
            arg0 += 1;
        } while (*arg0 != 0);
    }
    return total;
}
