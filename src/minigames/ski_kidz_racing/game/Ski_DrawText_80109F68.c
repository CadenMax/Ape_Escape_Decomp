#include "ctx.h"
#include "libgpu.h"

extern u32 *D_801403A4_curOt;
extern s16 D_80140366_textClut;
extern s16 D_801403D8_textGlyphCount;
extern s16 D_801403D0_bufIdx;
extern SPRT_8 D_80140D30_textGlyphs[][0x80];
extern void AddPrim(u32 *, SPRT_8 *);

// Each character is one SPRT_8 of D_80140D30_textGlyphs: x0 / y0 the pen, u0 = (c & 0xF) << 3, v0 = (c & 0x70) >> 1.
void Ski_DrawText_80109F68(s16 x, s16 y, u8 *str, s16 clut) {
    u8 c;
    s16 x0;
    u32 *t;
    SPRT_8 *g;

    x0 = x;
    t = D_801403A4_curOt + 0x43E;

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
                AddPrim(t, g);
            }

            x += 8;
        }
    }
}
