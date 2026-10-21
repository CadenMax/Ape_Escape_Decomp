#include "ctx.h"
#include "game.h"

typedef struct {
    u8 taD_8013F5C4[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    s16 row;                            // transfer row the sprite belongs to (0 monkeys, 1 items); lit when it equals D_8013F2B8_transferRow in state 0x1D
    s16 tpageX;                         // texture page VRAM x (getTPage x)
    s16 tpageY;                         // texture page VRAM y (getTPage y)
    u16 clutX;                          // CLUT VRAM x (getClut x)
    u16 clutY;                          // CLUT VRAM y (getClut y)
    s16 x;                              // screen x
    u16 y;                              // screen y (drawn at +0x10)
    s16 w;                              // sprite width
    s16 h;                              // sprite height
    u8 u;                               // texture u
    u8 pad13;
    u8 v;                               // texture v (CardMenu_PocketAnimateIcons_8013EB4C rewrites it per frame)
    u8 pad15;
} Item;

typedef struct {
    u8 u;
    u8 pad1;
    u8 v;
    u8 pad3;
    s16 w;
} Glyph;

extern Game D_800EC410_game;
extern Item D_8013F484_countItems[];
extern Glyph D_8013F5C4_countGlyphs[];
extern u16 D_8013F614_counts[];
extern s32 D_8013F2B8_transferRow;
extern s16 D_8013AF7E_state;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

s32 CardMenu_PocketDrawCounts_8013E628(void) {
    s32 d[3];
    Sprt *p;
    s32 i, j, n, x;
    s16 v;

    p = (Sprt *)D_800EC410_game.prim;

    for (i = 0; i < 12; i++) {
        if (D_8013F484_countItems[i].row == D_8013F2B8_transferRow && D_8013AF7E_state == 0x1D) {
            p->len = 4;
            p->code = 0x65;
        } else {
            p->len = 4;
            p->code = 0x64;
            p->r0 = 0x30;
            p->g0 = 0x30;
            p->b0 = 0x30;
        }

        p->clut = (D_8013F484_countItems[i].clutY << 6) | ((D_8013F484_countItems[i].clutX >> 4) & 0x3F);
        p->x0 = D_8013F484_countItems[i].x;

        if (D_8013F484_countItems[i].row == 0) {
            p->y0 = D_8013F484_countItems[i].y + 3;
            p->w = D_8013F5C4_countGlyphs[12].w;
            p->h = 9;
            p->u0 = D_8013F484_countItems[i].u + D_8013F5C4_countGlyphs[12].u;
            p->v0 = D_8013F484_countItems[i].v + D_8013F5C4_countGlyphs[12].v;
        } else {
            p->y0 = D_8013F484_countItems[i].y;
            p->w = D_8013F5C4_countGlyphs[10].w;
            p->h = 0xF;
            p->u0 = D_8013F484_countItems[i].u + D_8013F5C4_countGlyphs[10].u;
            p->v0 = D_8013F484_countItems[i].v + D_8013F5C4_countGlyphs[10].v;
        }

        p->y0 += 0x10;
        addp(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0], p);
        p++;
        v = D_8013F614_counts[i];

        if (i == 1) {
            v--;
        }

        d[0] = (s16)(v % 10);
        if (d[0] == 0) {
            d[0] = 10;
        }

        d[0]--;
        d[1] = (s16)((s16)(v % 100) / 10);
        if (d[1] == 0) {
            d[1] = 10;
        }

        d[1]--;
        d[2] = (s16)(v / 100);
        if (d[2] == 0) {
            d[2] = 10;
        }

        d[2]--;

        if (i == 0 || i == 6) {
            n = 3;
            x = D_8013F484_countItems[i].x + 0x34;
        } else {
            n = 2;
            x = D_8013F484_countItems[i].x + 0x26;
        }

        for (j = 0; j < n; j++) {
            if (D_8013F484_countItems[i].row == D_8013F2B8_transferRow && D_8013AF7E_state == 0x1D) {
                p->len = 4;
                p->code = 0x65;
            } else {
                p->len = 4;
                p->code = 0x64;
                p->r0 = 0x30;
                p->g0 = 0x30;
                p->b0 = 0x30;
            }

            p->clut = (D_8013F484_countItems[i].clutY << 6) | ((D_8013F484_countItems[i].clutX >> 4) & 0x3F);
            p->x0 = x - D_8013F5C4_countGlyphs[d[j]].w;
            p->y0 = D_8013F484_countItems[i].y + 0x10;
            p->w = D_8013F5C4_countGlyphs[d[j]].w;
            p->h = 0xF;
            p->u0 = D_8013F484_countItems[i].u + D_8013F5C4_countGlyphs[d[j]].u;
            p->v0 = D_8013F484_countItems[i].v + D_8013F5C4_countGlyphs[d[j]].v;
            addp(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0], p);
            p++;
            { s32 t = x - 2; x = t - D_8013F5C4_countGlyphs[d[j]].w; }
        }
    }

    ((u8 *)p)[3] = 1;
    ((u32 *)p)[1] = 0xE1000209;
    addp(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0], p);
    p = (Sprt *)((u8 *)p + 8);
    D_800EC410_game.prim = (u8 *)p;
    return 0;
}
