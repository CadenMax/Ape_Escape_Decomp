#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u32 uvclut;
    u16 w, h;
} Packet;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    Packet *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

extern Gfx D_800EC410;

/* One 24x24 HUD digit at (x, y); -1 draws the "x" sign (lives shows as "x4"). */
void Hud_DrawDigit_8005F7A0(s32 x, s32 y, s32 digit) {
    u32 u, v;
    Packet *p = D_800EC410.prim;
    u32 *ot = &D_800EC410.buf[D_800EC410.index].ot[4096];

    if (digit == -1)
        digit = 10;
    else
        digit = (digit + 9) % 10;
    p->len = 5;
    ((u8 *)&p->color)[3] = 0x67;
    p->w = 24;
    p->h = 24;
    p->mode = 0xE100021D;
    p->x = x;
    p->y = y;
    v = ((digit / 3) * 24 + 160) << 8;
    u = (digit % 3) * 24;
    u |= 0x7C370000;
    p->uvclut = v | u;
    addPrim24(ot, p);
    p++;
    D_800EC410.prim = p;
}
