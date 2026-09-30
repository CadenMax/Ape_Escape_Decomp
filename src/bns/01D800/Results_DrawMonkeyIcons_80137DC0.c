#include "ctx.h"
#include "game.h"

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
    u32 mode;
} DrMode;

typedef struct {
    s16 x, y;
} TextState;

extern Game D_800EC410_game;
extern TextState D_80139B70_textCursor;
extern Sprt *D_800EC414_gamePrim;
static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

void Results_DrawMonkeyIcons_80137DC0(void) {
    s32 i;
    s32 n;
    Sprt *p = D_800EC410_game.prim;
    u32 *ot = (u32 *)((u8 *)&((OtBuf *)D_800EC410_game.db[0].ot)[D_800EC410_game.bufIdx] + 0x4000);

    n = D_800EC410_game.monkeysCaught;
    for (i = 0; i < n; i++) {
        s32 x, y;
        x = D_80139B70_textCursor.x + (i % 8) * 24;
        y = D_80139B70_textCursor.y;
        p->x = x;
        y += (i / 8) * 24;
        p->y = y;
        p->len = 4;
        p->code = 0x67;
        p->w = 0x20;
        p->h = 0x20;
        p->v = (D_800EC410_game.frame % 10 >= 6) ? 0x40 : 0x60;
        p->u = 0xA0;
        p->clut = 0x3A7F;
        addp(ot, p);
        p++;
    }
    ((DrMode *)p)->len = 1;
    ((DrMode *)p)->mode = 0xE100024F;
    addp(ot, p);
    p++;
    D_800EC414_gamePrim = p;
}
