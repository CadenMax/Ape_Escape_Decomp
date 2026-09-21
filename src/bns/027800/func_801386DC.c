#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Packet;

typedef struct {
    s16 x, y;
    u16 clut, tpage;
    u32 *ot;
} TextState;

extern Packet *D_800EC414;
extern TextState D_80139CD0;
extern u8 D_80139BD0[];
extern u16 D_800AE9D2;

void func_801386DC(u8 *text) {
    Packet *p = D_800EC414;
    u32 ch;

    while ((ch = *text) != 0) {
        u32 *ot;
        u32 random, mode;

        p->len = 5;
        mode = (D_80139CD0.tpage & 0x9FF) | 0xE1000200;
        ((u8 *)&p->color)[3] = 0x67;
        random = (D_800AE9D2 = D_800AE9D2 * 5 + 1);
        p->mode = mode;
        p->x = D_80139CD0.x;
        p->y = D_80139CD0.y - ((random >> 8) & 1);
        p->u = (ch & 15) << 4;
        p->v = ch & 0xF0;
        p->clut = D_80139CD0.clut;
        p->w = 16;
        p->h = 16;
        ot = D_80139CD0.ot;
        addPrim24(ot, p);
        p++;
        D_80139CD0.x += D_80139BD0[ch];
        text++;
    }
    D_800EC414 = p;
}
