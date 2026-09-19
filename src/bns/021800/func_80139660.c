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
extern TextState D_8013B9D8;
extern u8 D_8013B61C[];

void func_80139660(u8 *text) {
    Packet *p = D_800EC414;
    s32 x = D_8013B9D8.x, y = D_8013B9D8.y;
    u32 ch;

    while ((ch = *text) != 0) {
        u32 *ot;

        p->color = 0x404040;
        p->len = 5;
        p->mode = (D_8013B9D8.tpage & 0x9FF) | 0xE1000200;
        ((u8 *)&p->color)[3] = 0x66;
        p->x = x;
        p->y = y;
        p->u = (ch & 15) << 4;
        p->v = ch & 0xF0;
        p->clut = D_8013B9D8.clut;
        p->w = 16;
        p->h = 16;
        ot = D_8013B9D8.ot;
        addPrim24(ot, p);
        p++;
        text++;
        x += D_8013B61C[ch];
    }
    D_8013B9D8.x = x;
    D_800EC414 = p;
}
