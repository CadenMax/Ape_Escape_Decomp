#include "ctx.h"

extern void *Text_NextGlyph_8008DE48(void *arg0, u16 *arg1);
extern void Text_DrawGlyph_8008DAB0(u16 arg0, s32 arg1, s32 arg2);

// Prints a glyph string (letters = ASCII - 0x31) at the pen position, e.g. the
// gadget help in the pause menu.
void Text_Print_8008DEA8(void *s) {
    u16 glyph;

    while (1) {
        s = Text_NextGlyph_8008DE48(s, &glyph);
        if (glyph == 0) {
            break;
        }
        Text_DrawGlyph_8008DAB0(glyph, 0x1F0, 0);
    }
}
