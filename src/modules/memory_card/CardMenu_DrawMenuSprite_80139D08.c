#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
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

// Mode 0x15 menu only: draws a 3-frame animated 48x64 sprite at (0x10A, 0xBE) (frame = frame counter / 4 % 3) and a static 80x64 panel at the same spot. Both go to the head of ot[0]; the panel is added second, so it is drawn first and the animated sprite lies over it.
s32 CardMenu_DrawMenuSprite_80139D08(void) {
    PolyFT4 *p = (PolyFT4 *)D_800EC410_game.prim;

    p->len = 9;
    p->code = 0x2D;
    p->clut = 0x3EE0;
    p->tpage = 8;
    p->x0 = 0x10A;
    p->y0 = 0xBE;
    p->x1 = 0x13A;
    p->y1 = 0xBE;
    p->x2 = 0x10A;
    p->y2 = 0xFE;
    p->x3 = 0x13A;
    p->y3 = 0xFE;
    p->u0 = 0xD0;
    p->v0 = (D_800EC410_game.frame >> 2) % 3 << 6;
    p->u1 = 0xFF;
    p->v1 = (D_800EC410_game.frame >> 2) % 3 << 6;
    p->u2 = 0xD0;
    p->v2 = ((D_800EC410_game.frame >> 2) % 3 << 6) + 0x3F;
    p->u3 = 0xFF;
    p->v3 = ((D_800EC410_game.frame >> 2) % 3 << 6) + 0x3F;
    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p++;
    p->clut = 0x3EDF;
    p->x1 = 0x15A;
    p->x3 = 0x15A;
    p->v0 = 0x80;
    p->v1 = 0x80;
    p->len = 9;
    p->code = 0x2D;
    p->tpage = 8;
    p->x0 = 0x10A;
    p->y0 = 0xBE;
    p->y1 = 0xBE;
    p->x2 = 0x10A;
    p->y2 = 0xFE;
    p->y3 = 0xFE;
    p->u0 = 0;
    p->u1 = 0x50;
    p->u2 = 0;
    p->v2 = 0xBF;
    p->u3 = 0x50;
    p->v3 = 0xBF;
    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p++;
    D_800EC410_game.prim = (u8 *)p;
    return 0;
}
