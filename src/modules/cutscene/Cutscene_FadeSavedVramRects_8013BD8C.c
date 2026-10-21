#include "ctx.h"
#include "cutscene.h"
#include "tag24.h"
#define _get_mode(dfe, dtd, tpage) ((0xe1000000)|((dtd)?0x0200:0)|((dfe)?0x0400:0)|((tpage)&0x9ff))
#define getTPage(tp, abr, x, y) ((((tp)&0x3)<<7)|(((abr)&0x3)<<5)|(((y)&0x100)>>4)|(((x)&0x3ff)>>6)|(((y)&0x200)<<2))

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} Tile;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Tpage;

extern u8 *D_800EC414_gamePrim;
extern CutRect D_8013C820_savedVramRects[];
extern s32 D_8013C850_savedVramRectCount;

static inline void addq(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

// No caller: six 64x256 semi-transparent SPRTs from the D_8013C820_savedVramRects rects with grey fade - 0x7F, then a subtractive full-screen tile of 2 * fade - 0xFF; returns via D_800EC414_gamePrim.
void Cutscene_FadeSavedVramRects_8013BD8C(u32 *ot, s32 fade) {
    Sprt *sp;
    Tpage *tp;
    Tile *t;
    u8 *p;
    s32 i;
    s32 c;
    CutRect *tx;
    s16 xx;

    c = (fade & 0xFF) * 2 - 0xFF;
    p = D_800EC414_gamePrim;
    tx = D_8013C820_savedVramRects;

    for (i = 0; i < D_8013C850_savedVramRectCount; i++) {
        sp = (Sprt *)p;
        sp->len = 4;
        sp->code = 0x66;
        sp->r0 = fade - 0x7F;
        sp->g0 = fade - 0x7F;
        sp->b0 = fade - 0x7F;
        sp->x0 = i << 6;
        sp->y0 = 0;
        sp->u0 = tx[i].x % 256;
        sp->v0 = 0;
        sp->w = 0x40;
        sp->h = 0x100;
        addq(ot, sp);
        tp = (Tpage *)(p + sizeof(Sprt));
        xx = tx[i].x / 256 * 256;
        tp->len = 1;
        tp->code = _get_mode(0, 1, getTPage(2, 1, xx, tx[i].y));
        addq(ot, tp);
        p += sizeof(Sprt) + sizeof(Tpage);

    }

    t = (Tile *)(tp + 1);
    t->len = 3;
    t->code = 0x62;

    if ((s16)c < 0) {
        c = 0;
    }

    t->w = 0x180;
    t->r0 = c;
    t->g0 = c;
    t->b0 = c;
    t->x0 = 0;
    t->y0 = 0;
    t->h = 0x100;
    addq(ot, t);
    tp = (Tpage *)(t + 1);
    tp->len = 1;
    tp->code = 0xE1000354;
    addq(ot, tp);
    D_800EC414_gamePrim = (u8 *)t; // the tile itself, not the end of the tpage after it (no caller)
}
