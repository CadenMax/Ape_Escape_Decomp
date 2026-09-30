#include "ctx.h"

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD;
    s16 unkE;
} Glyph;

extern u8 *D_800BCE6C_curOt;
extern s16 D_800BCE2E_textClut;
extern s16 D_800BCEA0_textGlyphCount;
extern s16 D_800BCE98_bufIdx;
extern Glyph D_80140D30_textGlyphs[][0x80];
extern void func_80127F58(u8 *, Glyph *);

void Ski_DrawText_80109F68(s16 x, s16 y, u8 *str, s16 arg3) {
    u8 c;
    s16 x0;
    u8 *t;
    Glyph *g;

    x0 = x;
    t = D_800BCE6C_curOt + 0x10F8;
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
                arg3 = D_800BCE2E_textClut + c - 0x10;
            }
        } else {
            if (c != 0x20) {
                c -= 0x20;
                if (D_800BCEA0_textGlyphCount >= 0x80) {
                    return;
                }
                g = &D_80140D30_textGlyphs[D_800BCE98_bufIdx][D_800BCEA0_textGlyphCount++];
                g->unkC = (c & 0xF) << 3;
                g->unkE = arg3;
                g->unk8 = x;
                g->unkA = y;
                g->unkD = (c & 0x70) >> 1;
                func_80127F58(t, g);
            }
            x += 8;
        }
    }
}
