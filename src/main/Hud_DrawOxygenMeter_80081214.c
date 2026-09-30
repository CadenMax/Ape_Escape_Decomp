#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3], len;
    u32 color;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} PolyF4;

extern Game D_800EC410_game;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }
extern s16 D_800F4E88_hudOxygen;
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);

// Draws the oxygen meter while Spike swims: one quad per 15 units of D_800F4E88_hudOxygen. The game's help
// text names it the "oxygen meter" (PAL .bin 0x29FDB3).
void Hud_DrawOxygenMeter_80081214(void) {
    PolyF4 *p;
    u32 *ot;
    s32 n;
    u32 color;
    s32 a;
    s32 s;
    s32 c;
    s32 i;
    s32 ns;
    s32 nc;

    p = (PolyF4 *)D_800EC410_game.prim;
    ot = (u32 *)((u8 *)&((OtBuf *)D_800EC410_game.db[0].ot)[D_800EC410_game.bufIdx] + 0x4000);
    ((Sprt *)p)->len = 5;
    ((Sprt *)p)->code = 0x67;
    ((Sprt *)p)->x = 0x118;
    ((Sprt *)p)->y = 0x1C;
    ((Sprt *)p)->v = 0xC0;
    ((Sprt *)p)->w = 0x40;
    ((Sprt *)p)->h = 0x40;
    ((Sprt *)p)->clut = 0x766B;
    ((Sprt *)p)->mode = 0xE100023A;
    ((Sprt *)p)->u = 0;
    addp(ot, p);
    n = D_800F4E88_hudOxygen;
    p = (PolyF4 *)((u8 *)p + sizeof(Sprt));
    if (n < 150) {
        color = 0xFF;
    } else if (n < 300) {
        color = 0xFFFF;
    } else {
        color = 0xFF3030;
    }
    s = func_8002FB70(a = -0x800);
    c = func_8002FC40(a);
    for (i = 0; i < n; i += 15) {
        p->len = 5;
        p->color = color;
        ((u8 *)&p->color)[3] = 0x28;
        p->y0 = 60 - ((s * 28) >> 12);
        p->y1 = 60 - ((s * 12) >> 12);
        p->x0 = ((c * 28) >> 12) + 312;
        p->x1 = ((c * 12) >> 12) + 312;
        ns = func_8002FB70(a + 0x40);
        p->y2 = 60 - ((ns * 28) >> 12);
        p->y3 = 60 - ((ns * 12) >> 12);
        nc = func_8002FC40(a + 0x40);
        p->x2 = ((nc * 28) >> 12) + 312;
        p->x3 = ((nc * 12) >> 12) + 312;
        addp(ot, p);
        p++;
        s = ns;
        c = nc;
        a += 0x40;
    }
    D_800EC410_game.prim = (u8 *)p;
}
