#include "ctx.h"
#include "boxing.h"

extern u8 D_8012C518_fontGlyphs[];

void Boxing_GetTextRect_80104CB4(u16 *text, RECT *out) {
    Boxing_TextRect_80102540(text, out, (struct Glyph *)D_8012C518_fontGlyphs);
}
