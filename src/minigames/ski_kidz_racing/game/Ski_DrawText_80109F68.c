#include "ctx.h"

typedef struct {
    u8 pad0[8];
    s16 x0;                             // SPRT_8 x0, pen x
    s16 y0;                             // SPRT_8 y0, pen y
    u8 u0;                              // SPRT_8 u0, (c & 0xF) << 3
    u8 v0;                              // SPRT_8 v0, (c & 0x70) >> 1
    s16 clut;                           // SPRT_8 clut
} Glyph;

extern u8 *D_801403A4_curOt;
extern s16 D_80140366_textClut;
extern s16 D_801403D8_textGlyphCount;
extern s16 D_801403D0_bufIdx;
extern Glyph D_80140D30_textGlyphs[][0x80];
extern void func_80127F58(u8 *, Glyph *);

void Ski_DrawText_80109F68(s16 x, s16 y, u8 *str, s16 clut) {
    u8 c;
    s16 x0;
    u8 *t;
    Glyph *g;

    x0 = x;
    t = D_801403A4_curOt + 0x10F8;
    for (;;) {
        c = *str++;
        if (c == 0) {
            return;
        }
        if (c < 0x20) {
            if (c == 0xA) {
                x = x0;
                y += 8;
            }
            if (c >= 0x10) {
                clut = D_80140366_textClut + c - 0x10;
            }
        } else {
            if (c != 0x20) {
                c -= 0x20;
                if (D_801403D8_textGlyphCount >= 0x80) {
                    return;
                }
                g = &D_80140D30_textGlyphs[D_801403D0_bufIdx][D_801403D8_textGlyphCount++];
                g->u0 = (c & 0xF) << 3;
                g->clut = clut;
                g->x0 = x;
                g->y0 = y;
                g->v0 = (c & 0x70) >> 1;
                func_80127F58(t, g);
            }
            x += 8;
        }
    }
}
