#include "ctx.h"
#include "game.h"
#include "tag24.h"
static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

typedef struct {
    s16 x, y, w, h;
} Rect;

extern Game D_800EC410_game;
extern void func_8002B3A0(void *, Rect *, s32, s32);
void Briefing_CopySplitRow_80139E44(s32 arg0) {
    s32 y;
    Game *g = &D_800EC410_game;
    u8 *p = g->prim;
    u32 *ot = g->ot;
    u32 *o;
    Rect rect;

    y = arg0;
    if (g->bufIdx != 0) {
        y += 0x100;
    }
    rect.x = 0x18;
    rect.y = y;
    rect.w = 0x80;
    rect.h = 1;
    func_8002B3A0(p, &rect, 0x200, 0);
    o = &ot[0xFFE];
    addp(o, p);
    p += 24;
    rect.x = 0x200;
    rect.y = 0;
    func_8002B3A0(p, &rect, 0x18, y);
    addp(ot, p);
    p += 24;
    g->prim = p;
}
