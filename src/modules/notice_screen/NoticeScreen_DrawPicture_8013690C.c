#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3], len;
    u32 code;
} Mode;

extern Game D_800EC410_game;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

s32 NoticeScreen_DrawPicture_8013690C(void) {
    Sprt *t;

    t = (Sprt *)D_800EC410_game.prim;
    *(u32 *)&t->r = 0x808080;
    t->len = 4;
    t->code = 0x64;
    t->x = 0;
    t->y = 0x10;
    t->w = 0xFF;
    t->h = 0xF0;
    t->clut = 0;
    t->u = 0;
    t->v = 0;
    addp(D_800EC410_game.ot, t);
    t++;
    ((Mode *)t)->len = 1;
    ((Mode *)t)->code = 0xE1000306;
    addp(D_800EC410_game.ot, t);
    t = (Sprt *)((u8 *)t + 8);
    *(u32 *)&t->r = 0x808080;
    t->len = 4;
    t->code = 0x64;
    t->x = 0xFF;
    t->y = 0x10;
    t->w = 0xC0;
    t->h = 0xF0;
    t->clut = 0;
    t->u = 0;
    t->v = 0;
    addp(D_800EC410_game.ot, t);
    t++;
    ((Mode *)t)->len = 1;
    ((Mode *)t)->code = 0xE100030A;
    addp(D_800EC410_game.ot, t);
    t = (Sprt *)((u8 *)t + 8);
    D_800EC410_game.prim = (u8 *)t;
    return 0;
}
