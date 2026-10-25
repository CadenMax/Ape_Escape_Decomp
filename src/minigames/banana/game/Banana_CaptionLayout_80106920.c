#include "ctx.h"
#include "libgpu.h"

typedef struct {
    u8 unk0[0x30];
    POLY_FT4 prims[17];
    u8 pad[0x2F8 - 0x30 - 17 * 0x28];
} Buf;

typedef struct {
    Buf bufs[2];
    u8 pad[0x620 - 0x2F8 * 2];
    u16 x;                              // screen X of the bar text
    u16 y;                              // screen Y of the text
    u8 pad2[0x2C5F - 0x624];
    u8 glyphCount;                      // glyphs in the text
} Obj;

void Banana_CaptionLayout_80106920(Obj *self) {
    s32 i, j;
    s32 x;
    s32 base;
    Buf *buf;
    POLY_FT4 *prim;

    base = self->x + (0x13 - self->glyphCount) * 8;

    for (i = 0; ; i++) {
        if (i >= 2) return;
        buf = &self->bufs[i];

        for (j = 0; j < self->glyphCount; j++) {
            prim = (POLY_FT4 *)((s32)buf + j * 0x28 + 0x30);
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
