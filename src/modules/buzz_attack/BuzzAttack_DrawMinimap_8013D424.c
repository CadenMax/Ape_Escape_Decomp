#include "ctx.h"
#include "game.h"
#include "player.h"
#include "monkey.h"
#include "tag24.h"
static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

// A textured sprite with its own draw-mode word (len 5).
typedef struct MapSprt {
    u8 tag[3], len;     // 0x00
    u32 mode;           // 0x04
    u8 r, g, b, code;   // 0x08
    union {
        struct {
            s16 x, y;
        } s;

        u32 w;
    } xy;               // 0x0C

    u16 uv;             // 0x10
    u16 clut;           // 0x12
    u32 wh;             // 0x14
} MapSprt;

extern Game D_800EC410_game;
extern void *D_800EC414_gamePrim;
extern Player D_800EC2A0_player;
extern Monkey D_800E55C0_monkeys[8];

// Race minimap: Spike's and monkey 0's markers over a map sprite, at two layouts (mode 0 / other).
// addp is the Briefing_DrawBlinkSprite idiom (setaddr24m on the OT): addPrim24 swaps t2/t4.
void BuzzAttack_DrawMinimap_8013D424(s32 mode) {
    MapSprt *p;
    u32 *ot;
    s32 bx, by, mx, my;

    ot = &D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm;
    p = D_800EC410_game.prim;

    if (mode == 0) {
        mx = 0x124;
        my = 0x64;
        bx = 0x140;
        by = 0xA4;
    } else {
        mx = 0x104;
        my = 0x64;
        bx = 0x128;
        by = 0x88;
    }

    p->len = 5;
    p->mode = 0xE1000226;
    p->code = 0x65;
    p->wh = 0x80008;
    p->uv = 0xF860;
    p->clut = 0x3F9B;
    p->xy.s.x = bx + (D_800EC2A0_player.posX >> 8);
    p->xy.s.y = by - (D_800EC2A0_player.posZ >> 8);
    addp(ot, p);
    p++;
    p->len = 5;
    p->mode = 0xE1000226;
    p->code = 0x65;
    p->wh = 0x80008;
    p->uv = 0xF868;
    p->clut = 0x3F9B;
    p->xy.s.x = bx + (D_800E55C0_monkeys[0].posX >> 8);
    p->xy.s.y = by - (D_800E55C0_monkeys[0].posZ >> 8);
    addp(ot, p);
    p++;
    p->xy.w = (my << 16) | mx;
    p->len = 5;
    p->mode = 0xE1000226;
    p->code = 0x65;
    p->clut = 0x3FDB;

    if (mode == 0) {
        p->wh = 0x800040;
        p->uv = 0x8000;
    } else {
        p->wh = 0x600060;
        p->uv = 0xA000;
    }

    addp(ot, p);
    p++;
    D_800EC414_gamePrim = p;
}
