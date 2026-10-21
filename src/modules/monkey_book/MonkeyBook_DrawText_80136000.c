#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 tpage;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 w;
    s16 h;
} SprtT;

extern Game D_800EC410_game;
extern u8 D_80139230_glyphWidths[];
extern s32 MonkeyBook_TextWidth_80136120(u8 *);

static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

void MonkeyBook_DrawText_80136000(u8 *str, s32 x, s32 y, s32 clutY) {
    u8 *prim = D_800EC410_game.prim;
    Tag *ot = (Tag *)D_800EC410_game.ot;
    SprtT *sprt;
    u8 c;

    if (x < 0) {
        x = 0xC0 - MonkeyBook_TextWidth_80136120(str) / 2;
    }

    for (c = *str; c != 0; c = *str) {
        sprt = (SprtT *)prim;
        sprt->len = 5;
        sprt->tpage = 0xE1000226;
        sprt->code = 0x67;
        sprt->x0 = x;
        sprt->y0 = y;
        sprt->u0 = (c & 0xF) << 4;
        sprt->v0 = c & 0xF0;
        sprt->clut = ((clutY + 0xF8) << 6) | 0x1C;
        sprt->w = 0x10;
        sprt->h = 0x10;
        addp(ot, prim);
        prim += 0x18;
        str++;
        x += D_80139230_glyphWidths[c];
    }

    D_800EC410_game.prim = prim;
}
