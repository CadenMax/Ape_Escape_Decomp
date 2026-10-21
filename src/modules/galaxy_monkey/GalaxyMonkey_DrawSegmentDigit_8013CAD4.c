#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 color;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} PolyF4;

typedef struct {
    u8 tag[3], len;
    u32 code;
} Mode;

extern Game D_800EC410_game;
extern u32 D_8013F3BC_segmentMasks[];
extern u8 D_8013F36C_segmentLines[][8];

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void GalaxyMonkey_DrawSegmentDigit_8013CAD4(s32 digit, s32 x, s32 y, s32 shift) {
    PolyF4 *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;
    s32 i;

    for (i = 0; i < 10; i++) {
        if (D_8013F3BC_segmentMasks[digit] & (1 << i)) {
            p->color = 0xFF00;
            p->len = 5;
            ((u8 *)&p->color)[3] = 0x28;
            p->x0 = x + (D_8013F36C_segmentLines[i][0] >> shift);
            p->y0 = y + (D_8013F36C_segmentLines[i][1] >> shift);
            p->x1 = x + (D_8013F36C_segmentLines[i][2] >> shift);
            p->y1 = y + (D_8013F36C_segmentLines[i][3] >> shift);
            p->x2 = x + (D_8013F36C_segmentLines[i][4] >> shift);
            p->y2 = y + (D_8013F36C_segmentLines[i][5] >> shift);
            p->x3 = x + (D_8013F36C_segmentLines[i][6] >> shift);
            p->y3 = y + (D_8013F36C_segmentLines[i][7] >> shift);
            addp(ot, p);
            p++;
        }
    }

    ((Mode *)p)->len = 1;
    ((Mode *)p)->code = 0xE1000220;
    addp(ot, p);
    p = (PolyF4 *)((Mode *)p + 1);
    D_800EC410_game.prim = p;
}
