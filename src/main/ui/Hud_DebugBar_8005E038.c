#include "ctx.h"
#include "game.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;

extern Game D_800EC410_game;
extern TILE *D_800EC414_gamePrim;

// Debug bar at y 0xE6, 4 px tall, width = the argument; blue under 200, yellow under 400, red above. Nothing in the game calls it (no call or pointer in any image); redirecting Countdown_Draw's call to it drew the bar in the running game.
void Hud_DebugBar_8005E038(s32 width) {
    TILE *p;
    u32 *ot;

    p = D_800EC410_game.prim;
    ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    ((u8 *)p)[3] = 3;
    p->code = 0x60;
    p->y0 = 0xE6;
    p->h = 4;
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->x0 = 0;
    p->w = width;

    if (width < 200) {
        p->b0 = 255;
    } else if (width < 400) {
        p->r0 = 255;
        p->g0 = 255;
    } else {
        p->r0 = 255;
    }

    p->tag = (p->tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0x00FFFFFF);
    p++;
    D_800EC414_gamePrim = p;
}
