#include "ctx.h"
#include "game.h"

typedef struct OTag {
    u32 addr : 24;
    u32 len : 8;
} OTag;

typedef struct PolyFT4 {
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
    u16 x1;
    u16 y1;
    u8 u1;
    u8 v1;
    u16 tpage;
    u16 x2;
    u16 y2;
    u8 u2;
    u8 v2;
    u16 pad0;
    u16 x3;
    u16 y3;
    u8 u3;
    u8 v3;
    u16 pad1;
} PolyFT4;

typedef struct Unk800DF898 {
    u16 x;                              // print origin x
    u16 unk2;
    u16 y;                              // print origin y
    u16 unk6;
    u16 offsetX;                        // pixels printed on the current line
    u16 unkA;
    s32 line;                           // line number; glyph y = y + line*8
} Unk800DF898;

extern Game D_800EC410_game;
extern Unk800DF898 D_800DF898_debugText;

// Draws a (w, h) textured quad (uv 0,0x18-0x40,0x28) at the debug-print cursor. No callers.
void DebugText_DrawQuad_8008CBB4(s32 w, s32 h) {
    PolyFT4 *p;
    OTag *ot;

    p = D_800EC410_game.prim;
    ot = (OTag *)&D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm;
    *(u32 *)&p->r0 = 0x808080;
    p->len = 9;
    p->code = 0x2C;
    p->x0 = D_800DF898_debugText.x + D_800DF898_debugText.offsetX;
    p->y0 = D_800DF898_debugText.y + D_800DF898_debugText.line * 8;
    p->x1 = p->x0 + w;
    p->y1 = p->y0;
    p->x2 = p->x0;
    p->y2 = p->y0 + h;
    p->x3 = p->x1;
    p->y3 = p->y2;
    p->u0 = 0;
    p->v0 = 0x18;
    p->u1 = 0x40;
    p->v1 = 0x18;
    p->u2 = 0;
    p->v2 = 0x28;
    p->u3 = 0x40;
    p->v3 = 0x28;
    p->clut = 0x7DBF;
    p->tpage = 0x1F;
    p->addr = ot->addr;
    ot->addr = (u32)p;
    D_800EC410_game.prim = p + 1;
}
