#include "ctx.h"

extern s16 D_8014040E_propTextCount;
extern s16 D_801403D8_textGlyphCount;

void Ski_ResetTextCounts_80109F58(void) {
    D_8014040E_propTextCount = 0;
    D_801403D8_textGlyphCount = 0;
}
