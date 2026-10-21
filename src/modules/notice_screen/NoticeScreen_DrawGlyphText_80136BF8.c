#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
} Sprt8;

extern Game D_800EC410_game;
extern u8 D_80136E98_glyphWidths[];
extern void SetDrawTPage(u8 *, s32, s32, s32);

// Not called anywhere in the module.
void NoticeScreen_DrawGlyphText_80136BF8(u8 *str, s32 x, s32 y, s32 clutY) {
    u8 *prim = D_800EC410_game.prim;
    Tag *ot = (Tag *)D_800EC410_game.ot;
    Sprt8 *sprt;
    u8 c;

    for (c = *str; c != 0; c = *str) {
        sprt = (Sprt8 *)prim;
        sprt->len = 3;
        sprt->code = 0x7D;
        sprt->x0 = x;
        sprt->y0 = y;
        sprt->u0 = (c & 0xF) << 4;
        sprt->v0 = c & 0xF0;
        sprt->clut = ((clutY + 0x100) << 6) | 0x1B;
        addPrim24(ot, prim);
        prim += 0x10;
        str++;
        x += D_80136E98_glyphWidths[c];
    }

    SetDrawTPage(prim, 0, 1, 0x16);
    addPrim24(ot, prim);
    prim += 8;
    D_800EC410_game.prim = prim;
}
