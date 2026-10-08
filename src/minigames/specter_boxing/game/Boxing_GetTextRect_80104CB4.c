#include "ctx.h"

extern u8 D_8012C518_fontGlyphs[];
extern void Boxing_TextRect_80102540(int a, int b, u8 *c);

void Boxing_GetTextRect_80104CB4(int text, int out) {
    Boxing_TextRect_80102540(text, out, D_8012C518_fontGlyphs);
}
