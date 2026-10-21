#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Packet;

extern Game D_800EC410_game;

typedef struct {
    s8 x, y;
} Pos;

extern s16 D_800EC388_playerCookies;
extern Pos D_800B02C0_cookiePos[];

// The cookie (health) display: one 32x32 cookie per point of the halfword
// D_800EC388_playerCookies at positions D_800B02C0_cookiePos[i], plus a 0x47 x 0x3F frame sprite at (0x18, 0x26).
// D_800EC388_playerCookies is the value the damage routine Player_Damage_8005E720 subtracts from.
void Hud_DrawCookies_8005E4D8(void) {
    s32 i;
    Packet *p = D_800EC410_game.prim;
    u32 *ot = &D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm;

    for (i = D_800EC388_playerCookies - 1; i >= 0; i--) {
        p->len = 5;
        p->mode = 0xE100020F;
        ((u8 *)&p->color)[3] = 0x67;
        p->clut = 0x367F;
        p->x = D_800B02C0_cookiePos[i].x;
        p->y = D_800B02C0_cookiePos[i].y;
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
    D_800EC410_game.prim = p;
}
