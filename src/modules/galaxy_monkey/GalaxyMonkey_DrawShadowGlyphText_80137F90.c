#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u32 color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Packet;

extern Game D_800EC410_game;
extern u16 D_800AE9D2_rand2;
extern u8 D_8013F088_glyphWidths[];

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

// Not called anywhere in the module: a leftover glyph-string drawer (16x16 font with a subtractive shadow and 1-px jitter).
void GalaxyMonkey_DrawShadowGlyphText_80137F90(s32 x, s32 y, u8 *text, s32 clutY) {
    Packet *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;
    u32 c;

    while ((c = *text) != 0) {
        p[0].len = 5;
        p[0].mode = 0xE1000226;
        ((u8 *)&p[0].color)[3] = 0x67;
        p[0].x = x;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        p[0].y = y - ((D_800AE9D2_rand2 >> 8) & 1);
        p[0].clut = (clutY << 6) | 0x1B;
        p[1].clut = 0xDB;
        p[0].w = 16;
        p[1].w = 16;
        p[0].h = 16;
        p[1].h = 16;
        p[1].u = p[0].u = (c & 0xF) << 4;
        p[1].v = p[0].v = c & 0xF0;
        addp(ot, p);
        p++;
        p[0].len = 5;
        ((u8 *)&p[0].color)[3] = 0x67;
        p[0].mode = 0xE1000246;
        p[0].x = x + 2;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        p[0].y = y - (((D_800AE9D2_rand2 >> 8) & 1) - 2);
        addp(ot, p);
        p++;
        text++;
        x += D_8013F088_glyphWidths[c];
    }

    D_800EC410_game.prim = p;
}
