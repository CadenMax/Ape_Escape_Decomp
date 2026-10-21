#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} Poly;

typedef struct {
    u32 addr:24, len:8;
} Tag;

typedef struct {
    Tag ot[4096];
    u8 pad[0x78];
} DrawBuf;

extern Game D_800EC410_game;
extern Poly *D_800EC414_gamePrim;

static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }

// Unreferenced: draws n 24x24 icons 16 px apart, the first k with u 0x80 and the rest with u 0xA0; the texture row flips between v 0 and v 0x20 on a 16-frame cycle (frame & 0xF >= 9).
s32 Briefing_DrawIconRow_80136394(s32 x, s32 y, s32 n, s16 k) {
    s32 i;
    Poly *p;
    s32 y0;

    i = 0;
    p = D_800EC410_game.prim;
    n = (s16)n;
    y0 = y;

    if (i < n) {
        y += 0x18;
        do {
        s32 xx = x + i * 16;
        *(u32 *)&p->r = 0x808080;
        p->len = 9;
        p->code = 0x2C;
        p->x0 = xx;
        p->y0 = y0;
        p->x1 = xx + 0x18;
        p->y1 = y0;
        p->x2 = xx;
        p->y2 = y;
        p->x3 = xx + 0x18;
        p->y3 = y;

        if ((D_800EC410_game.frame & 0xF) >= 9) {
            p->u0 = (i < k) ? 0x80 : 0xA0;
            p->v0 = 0x20;
            p->u1 = (i < k) ? 0xA0 : 0xC0;
            p->v1 = 0x20;
            p->u2 = (i < k) ? 0x80 : 0xA0;
            p->v2 = 0x40;
            p->u3 = (i < k) ? 0xA0 : 0xC0;
            p->v3 = 0x40;
        } else {
            p->u0 = (i < k) ? 0x80 : 0xA0;
            p->v0 = 0;
            p->u1 = (i < k) ? 0xA0 : 0xC0;
            p->v1 = 0;
            p->u2 = (i < k) ? 0x80 : 0xA0;
            p->v2 = 0x20;
            p->u3 = (i < k) ? 0xA0 : 0xC0;
            p->v3 = 0x20;
        }

        p->clut = 0x18B4;
        p->tpage = 0xD;
        {
            DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
            Tag *ot = buf->ot;
            addp(ot, p);
        }

        p++;
        } while (++i < n);
    }

    D_800EC414_gamePrim = p;
    return 0;
}
