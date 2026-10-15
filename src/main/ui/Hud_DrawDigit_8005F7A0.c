#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u32 uvclut;
    u16 w, h;
} Packet;

extern Game D_800EC410_game;

// One 24x24 HUD digit at (x, y); -1 draws cell 10, which the lives panel puts before the count (the "x" of "x4", seen in PCSX-Redux, in-game tests round 14).
void Hud_DrawDigit_8005F7A0(s32 x, s32 y, s32 digit) {
    u32 u, v;
    Packet *p = D_800EC410_game.prim;
    u32 *ot = &D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm;

    if (digit == -1)
        digit = 10;
    else
        digit = (digit + 9) % 10;
    p->len = 5;
    ((u8 *)&p->color)[3] = 0x67;
    p->w = 24;
    p->h = 24;
    p->mode = 0xE100021D;
    p->x = x;
    p->y = y;
    v = ((digit / 3) * 24 + 160) << 8;
    u = (digit % 3) * 24;
    u |= 0x7C370000;
    p->uvclut = v | u;
    addPrim24(ot, p);
    p++;
    D_800EC410_game.prim = p;
}
