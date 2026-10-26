#include "ctx.h"
#include "libgpu.h"
#include "banana.h"

void Banana_CaptionLayout_80106920(BananaCaption *self) {
    s32 i, j;
    s32 x;
    s32 base;
    POLY_FT4 *prim;
    u8 *buf;

    base = self->x + (0x13 - self->glyphCount) * 8;

    for (i = 0; ; i++) {
        if (i >= 2) return;

        // &self->glyphs[i][j] as byte offsets: the bytes keep the buffer's start, i * 0x2F8 from the caption, apart
        // from the glyph array's offset
        buf = (u8 *)self + i * sizeof(self->glyphs[0]);

        for (j = 0; j < self->glyphCount; j++) {
            prim = (POLY_FT4 *)(buf + j * sizeof(POLY_FT4) + offsetof(BananaCaption, glyphs));
            x = base + j * 16;
            prim->x0 = x;
            prim->y0 = self->y;
            prim->x1 = x + 16;
            prim->y1 = self->y;
            prim->x2 = x;
            prim->y2 = self->y + 16;
            prim->x3 = x + 16;
            prim->y3 = self->y + 16;
        }
    }
}
