#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Packet;

typedef struct {
    u32 ot[4096];
    u32 term;
    u8 pad[0x74];
} DrawBuf;

typedef struct {
    u32 flags;
    Packet *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

extern Gfx D_800EC410;

static inline void addp1(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }

/* Spike's 32x32 head icon of the lives counter; the pause screen follows it
 * with Hud_DrawDigit(-1) and Hud_DrawNumber(lives - 1). */
void Hud_DrawLivesIcon_8005F62C(s32 x, s32 y) {
    Gfx *g = &D_800EC410;
    Packet *p = g->prim;
    u32 *ot = &D_800EC410.buf[0].term + D_800EC410.index * (sizeof(DrawBuf) / 4);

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
    D_800EC410.prim = p;
}
