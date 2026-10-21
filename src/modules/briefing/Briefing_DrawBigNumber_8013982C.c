#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} TpSprt;

extern Game D_800EC410_game;
extern s32 D_8013B71C_countUp;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void Briefing_DrawBigNumber_8013982C(s32 x, s32 y, s32 n) {
    TpSprt *p;
    u32 *ot;
    s32 d;
    s32 q;

    if (D_8013B71C_countUp >> 1 < n) {
        n = D_8013B71C_countUp >> 1;
        D_8013B71C_countUp++;
    }

    p = D_800EC410_game.prim;
    ot = D_800EC410_game.ot;
    p->len = 5;
    p->mode = 0xE100024B;
    p->code = 0x65;
    p->x = x;
    p->y = y;
    p->w = 0x18;
    p->h = 0x20;
    q = n / 10;
    q = q ? q - 1 : 10;
    p->clut = 0x3677;
    p->u = (q % 3) * 24;
    p->v = (q / 3) * 32 + 0x40;
    addp(ot, p);
    p++;
    x += 0x18;
    p->len = 5;
    p->mode = 0xE100024B;
    p->code = 0x65;
    p->x = x;
    p->y = y;
    p->w = 0x18;
    p->h = 0x20;
    d = n % 10;
    d = d ? d - 1 : 9;
    p->clut = 0x3677;
    p->u = (d % 3) * 24;
    p->v = (d / 3) * 32 + 0x40;
    addp(ot, p);
    p++;
    D_800EC410_game.prim = p;
}
