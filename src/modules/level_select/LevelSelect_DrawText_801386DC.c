#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Packet;

typedef struct {
    s16 x, y;
    u16 clut, tpage;
    u32 *ot;
} TextState;

extern Packet *D_800EC414_gamePrim;
extern TextState D_80139CD0_textCursor;
extern u8 D_80139BD0_glyphWidths[];
extern u16 D_800AE9D2_rand2;

// Draws a NUL-terminated string at D_80139CD0_textCursor as 16x16 sprites from
// a font texture page: glyph c sits at u = (c & 15) * 16, v = c & 0xF0, and the
// pen advances by D_80139BD0_glyphWidths[c]. Strings in this module are stored
// as glyph indices, which read as ASCII after adding 0x31. Each glyph is
// nudged up by one pixel at random, giving a slight jitter.
void LevelSelect_DrawText_801386DC(u8 *text) {
    Packet *p = D_800EC414_gamePrim;
    u32 ch;

    while ((ch = *text) != 0) {
        u32 *ot;
        u32 random, mode;

        p->len = 5;
        mode = (D_80139CD0_textCursor.tpage & 0x9FF) | 0xE1000200;
        ((u8 *)&p->color)[3] = 0x67;
        random = (D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1);
        p->mode = mode;
        p->x = D_80139CD0_textCursor.x;
        p->y = D_80139CD0_textCursor.y - ((random >> 8) & 1);
        p->u = (ch & 15) << 4;
        p->v = ch & 0xF0;
        p->clut = D_80139CD0_textCursor.clut;
        p->w = 16;
        p->h = 16;
        ot = D_80139CD0_textCursor.ot;
        addPrim24(ot, p);
        p++;
        D_80139CD0_textCursor.x += D_80139BD0_glyphWidths[ch];
        text++;
    }

    D_800EC414_gamePrim = p;
}
