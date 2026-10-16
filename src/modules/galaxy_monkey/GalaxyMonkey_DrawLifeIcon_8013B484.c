#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u16 uv, clut;
    u32 size;
} Packet;

extern Game D_800EC410_game;

Packet *GalaxyMonkey_DrawLifeIcon_8013B484(s32 x, s32 y) {
    u32 *ot;
    Packet *p = D_800EC410_game.prim;

    p->len = 5;
    p->code = 0x65;
    p->uv = 0x40A0;
    p->mode = 0xE100020F;
    p->clut = 0x3A7F;
    p->x = x;
    p->y = y;
    p->size = 0x200020;
    ot = D_800EC410_game.ot;
    addPrim24(ot, p);
    return D_800EC410_game.prim = p + 1;
}
