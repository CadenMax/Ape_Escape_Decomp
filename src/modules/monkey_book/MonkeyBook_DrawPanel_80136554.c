#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

extern Game D_800EC410_game;
extern PolyFT4 *D_800EC414_gamePrim;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

// Not called anywhere in the module: a nine-piece variant of MonkeyBook_DrawBluePanel.
s32 MonkeyBook_DrawPanel_80136554(s32 x, s32 y, s32 w, s32 h) {
    PolyFT4 *p;
    u32 *ot;
    s32 i;
    s32 wm = w - 8;
    s32 hm = h - 8;

    p = D_800EC410_game.prim;
    ot = D_800EC410_game.ot;

    for (i = 0; i < 9; i++) {
        *((u8 *)p + 3) = 9;
        p->code = 0x2E;
        p->r0 = 0x40;
        p->g0 = 0x40;
        p->b0 = 0x40;

        switch (i) {
        case 0:
            p->x0 = x; p->y0 = y; p->x1 = x + 8; p->y1 = y;
            p->x2 = x; p->y2 = y + 8; p->x3 = x + 8; p->y3 = y + 8;
            p->u0 = 0x80; p->v0 = 0xA0; p->u1 = 0x88; p->v1 = 0xA0;
            p->u2 = 0x80; p->v2 = 0xA8; p->u3 = 0x88; p->v3 = 0xA8;
            break;
        case 1:
            p->x0 = x + 8; p->y0 = y; p->x1 = x + wm; p->y1 = y;
            p->x2 = x + 8; p->y2 = y + 8; p->x3 = x + wm; p->y3 = y + 8;
            p->u0 = 0x88; p->v0 = 0xA0; p->u1 = 0x90; p->v1 = 0xA0;
            p->u2 = 0x88; p->v2 = 0xA8; p->u3 = 0x90; p->v3 = 0xA8;
            break;
        case 2:
            p->x0 = x + w - 8; p->y0 = y; p->x1 = x + w; p->y1 = y;
            p->x2 = x + w - 8; p->y2 = y + 8; p->x3 = x + w; p->y3 = y + 8;
            p->u0 = 0x90; p->v0 = 0xA0; p->u1 = 0x98; p->v1 = 0xA0;
            p->u2 = 0x90; p->v2 = 0xA8; p->u3 = 0x98; p->v3 = 0xA8;
            break;
        case 3:
            p->x0 = x; p->y0 = y + 8; p->x1 = x + 8; p->y1 = y + 8;
            p->x2 = x; p->y2 = y + hm; p->x3 = x + 8; p->y3 = y + hm;
            p->u0 = 0x80; p->v0 = 0xA8; p->u1 = 0x88; p->v1 = 0xA8;
            p->u2 = 0x80; p->v2 = 0xB0; p->u3 = 0x88; p->v3 = 0xB0;
            break;
        case 4:
            p->x0 = x + 8; p->y0 = y + 8; p->x1 = x + wm; p->y1 = y + 8;
            p->x2 = x + 8; p->y2 = y + hm; p->x3 = x + wm; p->y3 = y + hm;
            p->u0 = 0x88; p->v0 = 0xA8; p->u1 = 0x90; p->v1 = 0xA8;
            p->u2 = 0x88; p->v2 = 0xB0; p->u3 = 0x90; p->v3 = 0xB0;
            break;
        case 5:
            p->x0 = x + w - 8; p->y0 = y + 8; p->x1 = x + w; p->y1 = y + 8;
            p->x2 = x + w - 8; p->y2 = y + hm; p->x3 = x + w; p->y3 = y + hm;
            p->u0 = 0x90; p->v0 = 0xA8; p->u1 = 0x98; p->v1 = 0xA8;
            p->u2 = 0x90; p->v2 = 0xB0; p->u3 = 0x98; p->v3 = 0xB0;
            break;
        case 6:
            p->x0 = x; p->y0 = y + h - 8; p->x1 = x + 8; p->y1 = y + h - 8;
            p->x2 = x; p->y2 = y + h; p->x3 = x + 8; p->y3 = y + h;
            p->u0 = 0x80; p->v0 = 0xB0; p->u1 = 0x88; p->v1 = 0xB0;
            p->u2 = 0x80; p->v2 = 0xB8; p->u3 = 0x88; p->v3 = 0xB8;
            break;
        case 7:
            p->x0 = x + 8; p->y0 = y + h - 8; p->x1 = x + wm; p->y1 = y + h - 8;
            p->x2 = x + 8; p->y2 = y + h; p->x3 = x + wm; p->y3 = y + h;
            p->u0 = 0x88; p->v0 = 0xB0; p->u1 = 0x90; p->v1 = 0xB0;
            p->u2 = 0x88; p->v2 = 0xB8; p->u3 = 0x90; p->v3 = 0xB8;
            break;
        case 8:
            p->x0 = x + w - 8; p->y0 = y + h - 8; p->x1 = x + w; p->y1 = y + h - 8;
            p->x2 = x + w - 8; p->y2 = y + h; p->x3 = x + w; p->y3 = y + h;
            p->u0 = 0x90; p->v0 = 0xB0; p->u1 = 0x98; p->v1 = 0xB0;
            p->u2 = 0x90; p->v2 = 0xB8; p->u3 = 0x98; p->v3 = 0xB8;
            break;
        }

        p->clut = 0x77AB;
        p->tpage = 0x5A;
        addp(ot, p);
        p++;
    }

    D_800EC414_gamePrim = p;
    return 0;
}
