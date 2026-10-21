#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    u32 xy;
    u16 uv;
    u16 clut;
    u32 wh;
} Packet;

extern Game D_800EC410_game;
extern u8 D_8013FD6C_edgeWarnings[4];

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void GalaxyMonkey_DrawEdgeWarnings_8013C850(void) {
    Packet *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;
    s32 i;

    if (D_800EC410_game.frame & 1) {
        return;
    }

    i = D_8013FD6C_edgeWarnings[0];
    if (i > 0) {
        D_8013FD6C_edgeWarnings[0] = i - 1;

        for (i = 0; i < 0x180; i += 0x20) {
            *(u32 *)&p->r = 0x606060;
            p->len = 5;
            p->mode = 0xE1000238;
            p->code = 0x66;
            p->xy = i | (8 << 16);
            p->uv = 0x2000;
            p->wh = 0x200020;
            p->clut = 0x3A9F;
            addp(ot, p);
            p++;
        }
    }

    i = D_8013FD6C_edgeWarnings[1];
    if (i > 0) {
        D_8013FD6C_edgeWarnings[1] = i - 1;

        for (i = 0; i < 0x180; i += 0x20) {
            *(u32 *)&p->r = 0x606060;
            p->len = 5;
            p->mode = 0xE1000238;
            p->code = 0x66;
            p->xy = i | (0xC8 << 16);
            p->uv = 0x2000;
            p->wh = 0x200020;
            p->clut = 0x3A9F;
            addp(ot, p);
            p++;
        }
    }

    i = D_8013FD6C_edgeWarnings[2];
    if (i > 0) {
        D_8013FD6C_edgeWarnings[2] = i - 1;

        for (i = 8; i < 0xE0; i += 0x20) {
            *(u32 *)&p->r = 0x606060;
            p->len = 5;
            p->mode = 0xE1000238;
            p->code = 0x66;
            p->xy = i << 16;
            p->uv = 0x2000;
            p->wh = 0x200020;
            p->clut = 0x3A9F;
            addp(ot, p);
            p++;
        }
    }

    i = D_8013FD6C_edgeWarnings[3];
    if (i > 0) {
        D_8013FD6C_edgeWarnings[3] = i - 1;

        for (i = 8; i < 0xE0; i += 0x20) {
            *(u32 *)&p->r = 0x606060;
            p->len = 5;
            p->mode = 0xE1000238;
            p->code = 0x66;
            p->xy = (i << 16) | 0x160;
            p->uv = 0x2000;
            p->wh = 0x200020;
            p->clut = 0x3A9F;
            addp(ot, p);
            p++;
        }
    }

    D_800EC410_game.prim = p;
}
