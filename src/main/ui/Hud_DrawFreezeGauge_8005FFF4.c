#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u32 color;
    u32 xy0, xy1, xy2;
    u32 term;
} Line3;

typedef struct {
    u8 tag[3], len;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
    u32 c2;
    u32 xy2;
    u32 c3;
    u32 xy3;
} PolyG4;

extern Game D_800EC410_game;
extern SVECTOR D_800A5B00_freezeGaugeModelPos;
extern VECTOR D_800A5B08_freezeGaugeModelScale;
extern u8 D_800F4DE0_itemModel15[];
extern void func_800A3820(void *, s32, s32);
extern void Model_DrawScreen_800207D4(void *, SVECTOR *, SVECTOR *, VECTOR *);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

// Stage-clock freeze gauge: bar of t * 42 / 60 (max 96, yellow when full) plus the spinning model D_800F4DE0_itemModel15; t = StageClock_GetFreeze_8005DD64(). Hud_Draw and Pause_Run, timed stages only.
void Hud_DrawFreezeGauge_8005FFF4(s32 t) {
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    VECTOR d;
    Line3 *l;
    s32 v;
    s32 x;
    u32 col;
    u32 p0, p1;
    u32 *ot;

    v = (t * 42) / 60;
    l = (Line3 *)D_800EC410_game.prim;
    ot = &((OtBuf *)D_800EC410_game.db[0].ot)[D_800EC410_game.bufIdx].ot[4096];
    if (v > 96) {
        v = 96;
        col = 0xFFFF;
    } else {
        col = 0xFF;
    }
    x = v + 0xA0;
    p0 = x | 0x340000;
    l->color = col | 0x808080;
    l->len = 5;
    ((u8 *)&l->color)[3] = 0x48;
    l->term = 0x55555555;
    l->xy0 = 0x3C00A0;
    l->xy1 = 0x3400A0;
    l->xy2 = p0;
    addp(ot, l);
    l++;
    l->color = col & 0x7F7F;
    p1 = x | 0x3C0000;
    l->len = 5;
    ((u8 *)&l->color)[3] = 0x48;
    l->term = 0x55555555;
    l->xy0 = 0x3C00A0;
    l->xy1 = p1;
    l->xy2 = p0;
    addp(ot, l);
    l++;
    ((PolyG4 *)l)->c0 = col | 0x202020;
    ((PolyG4 *)l)->c1 = col | 0x101010;
    ((PolyG4 *)l)->c2 = col | 0x101010;
    ((PolyG4 *)l)->len = 8;
    ((PolyG4 *)l)->c3 = col;
    ((PolyG4 *)l)->xy0 = 0x3400A0;
    ((PolyG4 *)l)->xy1 = p0;
    ((PolyG4 *)l)->xy2 = 0x3C00A0;
    ((PolyG4 *)l)->xy3 = p1;
    ((u8 *)&((PolyG4 *)l)->c0)[3] = 0x38;
    addp(ot, l);
    l = (Line3 *)((PolyG4 *)l + 1);
    D_800EC410_game.prim = (u8 *)l;
    a = D_800A5B00_freezeGaugeModelPos;
    func_800A3820(&c, 0, 8);
    *(s32 *)0x1F8003C8 = 2;
    c.vy = D_800EC410_game.frame << 6;
    b = c;
    d = D_800A5B08_freezeGaugeModelScale;
    Model_DrawScreen_800207D4(D_800F4DE0_itemModel15, &a, &b, &d);
}
