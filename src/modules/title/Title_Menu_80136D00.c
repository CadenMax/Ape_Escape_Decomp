#include "ctx.h"
#include "pad.h"
#include "tag24.h"
#include "game.h"

typedef struct {
    u8 tag[3];
    u8 len;
    u32 tpage;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} TSprt;


extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern s32 D_8013786C_cursor;
extern s16 D_80137838_fadeState;
extern s32 D_80137830_subState;
extern s16 D_8013783C_idleTimer;

extern void Sound_PlaySE_800878D0(s32);

// LOAD GAME / NEW GAME menu. D_8013786C_cursor: 0 = LOAD GAME, 1 = NEW GAME
// (checked at runtime). Up/Down move and reset the idle timer; Circle, Cross or
// Start confirm. Input is read only once the fade-in is done (fade state 1) and
// only while game.libCryptFailed is 0.
s32 Title_Menu_80136D00(void) {
    TSprt *p;
    u32 *ot;
    s32 sel;
    s32 btn;
    Game *g;
    u32 m;

    g = &D_800EC410_game;
    m = (g->frame >> 2) % 3;
    p = g->prim;
    ot = g->ot;
    p->len = 5;
    p->tpage = 0xE100023A;
    p->code = 0x65;
    p->y = D_8013786C_cursor * 24 + (m + 0x80);
    p->x = 0x7C;
    *(u32 *)&p->u = 0x7DEBA0A0;
    p->w = 0x20;
    p->h = 0x20;
    {
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p++;
    p->len = 5;
    p->code = 0x65;
    p->tpage = 0xE100022B;
    p->x = 0x90;
    p->w = 0x60;
    *(u16 *)&p->u = 0x20A0;
    p->h = 0x20;
    p->y = 0x98;
    p->clut = D_8013786C_cursor == 0 ? 0x3E2F : 0x3E6F;
    {
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p++;
    p->len = 5;
    p->code = 0x65;
    *(u16 *)&p->u = 0xA0;
    p->tpage = 0xE100022B;
    p->x = 0x90;
    p->y = 0xA8;
    p->w = 0x60;
    p->h = 0x20;
    p->clut = D_8013786C_cursor == 0 ? 0x3E6F : 0x3E2F;
    {
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p++;
    sel = D_80137838_fadeState;
    g->prim = p;

    if (sel == 1) {
        if ((u16)g->libCryptFailed != 0) {
            return 0;
        }

        btn = D_800E53E0_pad.changed & D_800E53E0_pad.held;
        if (btn & 0x860) {
            Sound_PlaySE_800878D0(2);

            if (D_8013786C_cursor == 0) {
                D_80137830_subState = 2;
            } else if (D_8013786C_cursor == sel) {
                D_80137830_subState = sel;
            }
        } else if (btn & 0x1000) {
            Sound_PlaySE_800878D0(0);

            if (--D_8013786C_cursor < 0) {
                D_8013786C_cursor = sel;
            }

            D_8013783C_idleTimer = 0;
        } else if (btn & 0x4000) {
            Sound_PlaySE_800878D0(0);

            if (++D_8013786C_cursor >= 2) {
                D_8013786C_cursor = 0;
            }

            D_8013783C_idleTimer = 0;
        }
    }

    return 0;
}
