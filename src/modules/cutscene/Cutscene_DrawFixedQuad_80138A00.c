#include "ctx.h"
#include "tag24.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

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

// Adds one fixed POLY_FT4 (screen 0xDC,0xAA-0x16C,0xCE, uv 0x40,0xC0-0xFF,0xEF, tpage 0x2C, clut 0x3830, grey 0x80) at ot[1]; only caller command 25 during in-game scene 7.
void Cutscene_DrawFixedQuad_80138A00(void) {
    PolyFT4 *p = (PolyFT4 *)D_800EC410_game.prim;

    p->len = 9;
    p->code = 0x2C;
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    p->x0 = 0xDC;
    p->y0 = 0xAA;
    p->x1 = 0x16C;
    p->y1 = 0xAA;
    p->x2 = 0xDC;
    p->y2 = 0xCE;
    p->x3 = 0x16C;
    p->y3 = 0xCE;
    p->u0 = 0x40;
    p->v0 = 0xC0;
    p->u1 = 0xFF;
    p->v1 = 0xC0;
    p->u2 = 0x40;
    p->v2 = 0xEF;
    p->u3 = 0xFF;
    p->v3 = 0xEF;
    p->tpage = 0x2C;
    p->clut = 0x3830;
    p->code = (p->code & ~1) | 2;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = &buf->ot[1];
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    D_800EC410_game.prim = (u8 *)(p + 1);
}
