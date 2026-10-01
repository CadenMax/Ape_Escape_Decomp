#include "ctx.h"

extern s16 D_800BCED6_propTextCount;
extern s16 D_800BCEA0_textGlyphCount;

void Ski_ResetTextCounts_80109F58(void) {
    D_800BCED6_propTextCount = 0;
    D_800BCEA0_textGlyphCount = 0;
}
