#include "ctx.h"

u8 *Text_NextGlyph_8008DE48(u8 *s, u16 *out) {
    u16 ch;
    u16 glyph;

    glyph = *s;
    s++;
    ch = glyph;
    if (ch == 0xA) {
        glyph = *s | 0x100;
        s++;
    } else if (ch == 0xB) {
        glyph = *s | 0x200;
        s++;
    }

    *out = glyph;
    return s;
}
