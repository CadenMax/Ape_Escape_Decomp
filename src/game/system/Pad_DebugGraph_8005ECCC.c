#include "ctx.h"
#include "game.h"
#include "pad.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} PolyF4;

extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;

void Pad_DebugGraph_8005ECCC(void) {
    s32 i;
    s32 j0, j1, j2;
    s32 x;
    PolyF4 *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    s32 pos = D_800E53E0_pad.head;

    for (i = 0; i < 38; i++) {
        x = i * 10;
        j0 = (pos - i + 40) % 40;
        j1 = (j0 + 39) % 40;
        j2 = (j1 + 39) % 40;
        p->len = 5;
        p->code = 0x28;
        p->r = 0;
        p->g = 0;
        p->b = 0xFF;
        p->x0 = 0x154 - x;
        p->y0 = 0x78;
        p->x1 = 0x154 - x;
        p->y1 = 0x78 - (D_800E53E0_pad.samples[j1].b[1] / 2 - D_800E53E0_pad.samples[j2].b[1] / 2);
        p->x2 = 0x15E - x;
        p->y2 = 0x78;
        p->x3 = 0x15E - x;
        p->y3 = 0x78 - (D_800E53E0_pad.samples[j0].b[1] / 2 - D_800E53E0_pad.samples[j1].b[1] / 2);
        { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }
        p++;
        p->len = 5;
        p->code = 0x28;
        p->r = 0xFF;
        p->g = 0;
        p->b = 0;
        p->x0 = 0x154 - x;
        p->y0 = 0x78;
        p->x1 = 0x154 - x;
        p->y1 = 0x78 - D_800E53E0_pad.samples[j1].b[1] / 2;
        p->x2 = 0x15E - x;
        p->y2 = 0x78;
        p->x3 = 0x15E - x;
        p->y3 = 0x78 - D_800E53E0_pad.samples[j0].b[1] / 2;
        { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }
        p++;
    }

    D_800EC410_game.prim = p;
}
