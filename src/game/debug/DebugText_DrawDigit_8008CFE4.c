#include "ctx.h"
#include "game.h"

typedef struct OTag {
    u32 addr : 24;
    u32 len : 8;
} OTag;

typedef struct Sprt {
    u32 addr : 24;
    u32 len : 8;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    u16 x0;
    u16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    u16 w;
    u16 h;
} Sprt;

typedef struct Mode {
    u32 addr : 24;
    u32 len : 8;
    u32 code;
} Mode;

typedef struct Unk800DF898 {
    u16 x;                              // print origin x
    u16 unk2;
    u16 y;                              // print origin y
} Unk800DF898;

extern Game D_800EC410_game;
extern Unk800DF898 D_800DF898_debugText;

// Draws one 24x24 icon n (5 per row, clut 0x3FDC) at the debug-print position. No callers.
void DebugText_DrawDigit_8008CFE4(s16 n) {
    Sprt *p;
    OTag *ot;

    p = D_800EC410_game.prim;
    ot = (OTag *)&D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm;
    *(u32 *)&p->r0 = 0x808080;
    p->len = 4;
    p->code = 0x64;
    p->clut = 0x3FDC;
    p->w = 0x18;
    p->h = 0x18;
    p->u0 = (s16)(n % 5) * 24;
    p->v0 = (s16)(n / 5) * 24 - 0x80;
    p->x0 = D_800DF898_debugText.x;
    p->y0 = D_800DF898_debugText.y;
    p->addr = ot->addr;
    ot->addr = (u32)p;
    p = (Sprt *)((u8 *)p + 0x14);
    ((Mode *)p)->len = 1;
    ((Mode *)p)->code = 0xE100028D;
    ((Mode *)p)->addr = ot->addr;
    ot->addr = (u32)p;
    p = (Sprt *)((u8 *)p + 8);
    D_800EC410_game.prim = p;
}
