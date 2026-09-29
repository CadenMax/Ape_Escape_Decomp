#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u32 color;
    s16 x, y;
} Dot;

typedef struct {
    u32 addr:24, len:8;
} Tag;

typedef struct {
    Tag ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    Dot *prim;
    Tag *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

extern Gfx D_800EC410;
extern Dot *D_800EC414;

/* Draws 300 white dots at pseudo-random screen positions (a starfield or
 * noise effect). Nothing in this module calls it. */
void func_80138848(void) {
    s32 state = 0, i = 0;
    Dot *p = D_800EC410.prim;
    DrawBuf *buf = &D_800EC410.buf[D_800EC410.index];
    Tag *ot = &buf->ot[4095];

    do {
        s32 x;

        state = (state * 87 + 1) & 511;
        x = state;
        state = (state * 87 + 1) & 511;
        p->color = 0xFFFFFF;
        p->len = 2;
        ((u8 *)&p->color)[3] = 0x68;
        p->x = x;
        p->y = state;
        addPrim24(ot, p);
        p++;
        i++;
    } while (i < 300);
    D_800EC414 = p;
}
