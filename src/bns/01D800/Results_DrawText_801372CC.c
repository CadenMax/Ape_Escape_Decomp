#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

typedef struct {
    s16 x, y;
    u16 clut, tpage;
    u32 *ot;
    s32 scale;
} TextState;

extern PolyFT4 *D_800EC414_gamePrim;
extern TextState D_80139B70_textCursor;
extern u8 D_80139A04_glyphWidths[];
static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

// Draws a glyph string as textured quads scaled to D_80139B70_textCursor.scale
// pixels per glyph (16 = normal size).
void Results_DrawText_801372CC(u8 *text) {
    PolyFT4 *p = D_800EC414_gamePrim;
    s32 x = D_80139B70_textCursor.x, y = D_80139B70_textCursor.y;
    s32 scale = D_80139B70_textCursor.scale;
    u32 ch;

    for (; (ch = *text) != 0; text++) {
        u32 *ot;
        s32 u, v;

        p->x1 = x + scale - 1;
        p->x3 = x + scale - 1;
        u = (ch & 0xF) << 4;
        v = ch & 0xF0;
        p->u0 = u;
        p->u2 = u;
        p->v0 = v;
        p->v1 = v;
        p->len = 9;
        p->code = 0x2F;
        p->x0 = x;
        p->x2 = x;
        p->y0 = y;
        p->y1 = y;
        p->y2 = y + scale - 1;
        p->y3 = y + scale - 1;
        p->u1 = u + 15;
        p->u3 = u + 15;
        p->v2 = v + 15;
        p->v3 = v + 15;
        p->clut = D_80139B70_textCursor.clut;
        p->tpage = D_80139B70_textCursor.tpage;
        addp(D_80139B70_textCursor.ot, p);
        p++;
        x += (D_80139A04_glyphWidths[ch] * scale) / 16;
    }
    D_80139B70_textCursor.x = x;
    D_800EC414_gamePrim = p;
}
