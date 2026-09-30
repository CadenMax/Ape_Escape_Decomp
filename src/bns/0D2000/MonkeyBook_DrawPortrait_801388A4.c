#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y, w, h;
} Tile;

typedef struct {
    u8 tag[3], len;
    u32 code;
} Mode;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

extern Game D_800EC410_game;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

s32 MonkeyBook_DrawPortrait_801388A4(void) {
    Sprt *t;

    t = (Sprt *)D_800EC410_game.prim;
    t->len = 4;
    t->code = 0x65;
    t->clut = 0x3F5C;
    t->x = 0x28;
    t->y = 0x58;
    t->w = 0x80;
    t->h = 0x60;
    t->u = 0;
    t->v = 0;
    addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
    t = (Sprt *)((u8 *)t + 0x14);
    ((Mode *)t)->len = 1;
    ((Mode *)t)->code = 0xE1000289;
    addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
    t = (Sprt *)((u8 *)t + 8);
    D_800EC410_game.prim = (u8 *)t;
    return 0;
}
