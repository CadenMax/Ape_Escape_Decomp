#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 rgbc;
    u32 xy0;
    u32 uv0clut;
    u32 xy1;
    u32 uv1tpage;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} Poly;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

extern Game D_800EC410_game;
extern s32 rcos(s32);
extern s32 rsin(s32);

// Draws the lock-on marker centred at screen (x, y): textured squares rotated by i and sized i * 3 + 0x14 for i = n + 4, n + 2, n (just i = 0 when n is 0), the outer two dimmer, so it shrinks as n counts down (in the running game it closes in onto the target). Slingshot_UpdateLockOn_8007A38C calls it for each D_800F5150_slingLockOns entry (the targets PlayerShot_Fire mode 3 aims at).
void Slingshot_DrawLockOnRing_80085ED8(s16 x, s16 y, s32 n) {
    Poly *p;
    DrawBuf *b;
    s32 i;
    s32 ang;
    s32 c;
    s32 s;

    p = D_800EC410_game.prim;
    b = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    i = n;

    if (n > 0) {
        i = n + 4;
    }

    for (; i >= n; i -= 2) {
        ang = (i << 15) / 360;
        c = (rcos(ang) * (i * 3 + 0x14)) >> 12;
        s = (rsin(ang) * (i * 3 + 0x14)) >> 12;
        p->len = 9;

        if (i == n) {
            p->rgbc = 0x2E808080;
        } else {
            p->rgbc = 0x2E404040;
        }

        p->xy0 = ((y + s) << 16) | ((x + c) & 0xFFFF);
        p->xy1 = ((y - c) << 16) | ((x + s) & 0xFFFF);
        p->xy2 = ((y + c) << 16) | ((x - s) & 0xFFFF);
        p->xy3 = ((y - s) << 16) | ((x - c) & 0xFFFF);
        p->uv0clut = 0x7D6D00D8;

        if (i == n) {
            p->uv1tpage = 0x1B00F6;
        } else {
            p->uv1tpage = 0x7B00F6;
        }

        p->uv2 = 0x1ED8;
        p->uv3 = 0x1EF6;
        p->addr = b->ot[1].addr;
        b->ot[1].addr = (u32)p;
        p++;
    }

    D_800EC410_game.prim = p;
}
