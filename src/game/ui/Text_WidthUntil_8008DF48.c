#include "ctx.h"

extern u8 D_800B3700_textWidths[];
extern void *Text_NextGlyph_8008DE48(void *arg0, u16 *arg1);

s32 Text_WidthUntil_8008DF48(void *s, u16 stop) {
    u16 glyph;
    void *p;
    s32 total;

    p = s;
    total = 0;

    for (;;) {
        p = Text_NextGlyph_8008DE48(p, &glyph);

        if (glyph == stop) {
            break;
        }

        total += D_800B3700_textWidths[glyph];
    }

    return total;
}
