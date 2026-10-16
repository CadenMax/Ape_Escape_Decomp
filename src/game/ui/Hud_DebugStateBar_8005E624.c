#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} Prim;

extern Game D_800EC410_game;
static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }
extern s32 D_800EC310_playerStateFlags[];

// Debug bar at (10, 0x28), 8 px tall, (8 - n) * 32 long for the low nibble n of the player's stateFlags (D_800EC310_playerStateFlags = player +0x70; none when n is 0), green at the left, its right end redder the longer it is. Nothing in the game calls it; redirecting Countdown_Draw's call to it drew the bar in the running game.
void Hud_DebugStateBar_8005E624(void) {
    Prim *p = D_800EC410_game.prim;
    s32 k;
    s32 x;
    s32 c;
    u32 *ot;

    p->len = 9;
    p->code = 0x3A;
    p->mode = 0xE1000200;
    k = D_800EC310_playerStateFlags[0] & 0xF;
    if (k != 0)
        k = 8 - k;
    p->x0 = 10;
    p->y0 = 0x28;
    p->x1 = k * 32 + 10;
    p->y1 = 0x28;
    p->y2 = 0x30;
    p->x3 = k * 32 + 10;
    p->g0 = 0xFF;
    p->g2 = 0xFF;
    p->x2 = 10;
    p->y3 = 0x30;
    p->r0 = 0;
    p->b0 = 0;
    p->r2 = 0;
    p->b2 = 0;
    p->r1 = k * 30;
    p->g1 = ~(k * 30);
    p->b1 = 0;
    p->r3 = k * 30;
    p->g3 = ~(k * 30);
    p->b3 = 0;
    ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    addp(ot, p);
    p++;
    D_800EC410_game.prim = p;
}
