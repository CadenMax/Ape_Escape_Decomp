#include "ctx.h"

extern u8 D_800B3700_textWidths[];
extern void *Text_NextGlyph_8008DE48(void *arg0, u16 *arg1);

s32 Text_WidthUntil_8008DF48(void *arg0, u16 arg1) {
    u16 sp10;
    void *p;
    s32 total;

    p = arg0;
    total = 0;
    for (;;) {
        p = Text_NextGlyph_8008DE48(p, &sp10);
        if (sp10 == arg1) {
            break;
        }
        total += D_800B3700_textWidths[sp10];
    }
    return total;
}
