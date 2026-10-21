#include "ctx.h"

extern s32 Text_NextGlyph_8008DE48(s32 arg0, u16 *arg1);
extern void Text_DrawGlyph_8008DAB0(s32 a, s32 b, s32 c);

void Cutscene_DrawString_8013ADB0(s32 str, s32 color) {
    u16 glyph;

    while (1) {
        str = Text_NextGlyph_8008DE48(str, &glyph);

        if (glyph == 0) {
            break;
        }

        Text_DrawGlyph_8008DAB0(glyph, color, 0);
    }
}
