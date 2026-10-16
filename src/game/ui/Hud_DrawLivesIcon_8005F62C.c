#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Packet;

extern Game D_800EC410_game;

static inline void addp1(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }

// 32x32 icon of the lives counter; both callers, Hud_DrawLivesPanel and
// the pause screen (Pause_Run), draw Hud_DrawDigit(-1) and
// Hud_DrawNumber(lives - 1) beside it.
void Hud_DrawLivesIcon_8005F62C(s32 x, s32 y) {
    Game *g = &D_800EC410_game;
    Packet *p = g->prim;
    u32 *ot = &D_800EC410_game.db[0].otTerm + D_800EC410_game.bufIdx * (sizeof(DrawBuffer) / 4);

    p->len = 5;
    ((u8 *)&p->color)[3] = 0x67;
    p->v = 0x60;
    p->u = 0xC0;
    p->clut = 0x3AFF;
    p->w = 32;
    p->h = 32;
    p->x = x;
    p->mode = 0xE100024F;
    p->y = y;
    addp1(ot, p);
    p++;
    D_800EC410_game.prim = p;
}
