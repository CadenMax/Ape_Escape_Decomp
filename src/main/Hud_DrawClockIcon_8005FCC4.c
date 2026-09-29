#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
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

/* Animated 16x16 clock icon drawn next to the stage clock (Hud_DrawTime) in
 * timed stages. */
void Hud_DrawClockIcon_8005FCC4(s32 x, s32 y, s32 frame) {
    Packet *p = D_800EC410.prim;
    u32 *ot = (u32 *)((u8 *)&D_800EC410.buf[D_800EC410.index] + 0x4000);

    frame >>= 3;
    p->len = 5;
    ((u8 *)&p->color)[3] = 0x65;
    p->x = x;
    p->mode = 0xE100021D;
    p->y = y;
    p->u = (frame % 4) * 16 + 80;
    p->v = ((frame % 8) / 4) * 16 - 32;
    p->w = 16;
    p->h = 16;
    p->clut = 0x7CB7;
    addPrim24(ot, p);
    p++;
    D_800EC410.prim = p;
}
