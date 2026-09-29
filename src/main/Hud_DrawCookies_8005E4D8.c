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

typedef struct {
    s8 x, y;
} Pos;

extern s16 D_800EC388;
extern Pos D_800B02C0[];

// The cookie (health) display: one 32x32 cookie per point of the halfword
// D_800EC388 at positions D_800B02C0[i], plus the arc frame at top left.
// D_800EC388 is the value the damage routine Player_Damage_8005E720 subtracts from.
void Hud_DrawCookies_8005E4D8(void) {
    s32 i;
    Packet *p = D_800EC410.prim;
    u32 *ot = (u32 *)((u8 *)&D_800EC410.buf[D_800EC410.index] + 0x4000);

    for (i = D_800EC388 - 1; i >= 0; i--) {
        p->len = 5;
        p->mode = 0xE100020F;
        ((u8 *)&p->color)[3] = 0x67;
        p->clut = 0x367F;
        p->x = D_800B02C0[i].x;
        p->y = D_800B02C0[i].y;
        p->w = 32;
        p->h = 32;
        p->u = 0xE0;
        p->v = 0x60;
        addPrim24m(ot, p);
        p++;
    }
    p->len = 5;
    ((u8 *)&p->color)[3] = 0x67;
    p->u = 0x80;
    p->v = 0x40;
    p->w = 0x47;
    p->h = 0x3F;
    p->x = 0x18;
    p->y = 0x26;
    p->mode = 0xE100021A;
    p->clut = 0x7A2B;
    addPrim24m(ot, p);
    p++;
    D_800EC410.prim = p;
}
