#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    u16 w, h;
} Sprt;

typedef struct {
    u8 tag[3], len;
    u32 code;
} Mode;

extern Game D_800EC410_game;
extern Sprt *D_800EC414_gamePrim;

static inline void addp0(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }
static inline void addp1(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

// Row of monkey heads at the bottom right (seen in the running game): D_800EC410_game+0x8190
// (monkeysToCatch) icons, the first +0x816E (monkeysCaught) drawn with a different sprite. Levels
// 0x11 and 0x16..0x1E draw a single blinking icon instead unless clearStatus is 2. Nothing is drawn
// with clearStatus 1, with no monkeys to catch, or in level 0x1E with clearStatus 2.
void Hud_DrawMonkeyIcons_8005F310(s32 x, s32 y) {
    Sprt *p;
    u32 *ot;
    s32 step;
    u8 w;
    s32 i;
    u8 v;

    p = D_800EC410_game.prim;
    ot = &D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm;

    if (D_800EC410_game.clearStatus == 1) {
        return;
    }

    if (D_800EC410_game.monkeysToCatch == 0) {
        return;
    }

    if (D_800EC410_game.clearStatus == 2 && D_800EC410_game.stage == 0x1E) {
        return;
    }

    if ((D_800EC410_game.stage == 0x11 || (u16)(D_800EC410_game.stage - 0x16) < 9) && D_800EC410_game.clearStatus != 2) {
        p->len = 4;
        p->code = 0x65;
        p->x = x;
        p->y = y;
        v = 0xA0;

        if (D_800EC410_game.frame % 10 >= 6) {
            v = 0x80;
        }

        p->u = 0xE0;
        p->clut = 0x37FF;
        p->v = v;
        p->w = 0x20;
        p->h = 0x20;
        addp0(ot, p);
        p++;
    } else {
        step = 200 / D_800EC410_game.monkeysToCatch;
        if (step > 32) {
            step = 32;
        }

        for (i = 0; i < D_800EC410_game.monkeysToCatch; i++) {
            if (i < D_800EC410_game.monkeysCaught) {
                p->len = 4;
                p->code = 0x67;
                p->x = x;
                p->y = y;
                w = 0x60;

                if (D_800EC410_game.frame % 10 >= 6) {
                    w = 0x40;
                }

                p->v = w;
                p->u = 0x80;
                p->clut = 0x3A3F;
                p->w = 0x20;
                p->h = 0x20;
                addp0(ot, p);
                p++;
            } else {
                p->len = 4;
                p->code = 0x67;
                p->x = x;
                p->y = y;
                w = 0x60;

                if (D_800EC410_game.frame % 10 >= 6) {
                    w = 0x40;
                }

                p->v = w;
                p->u = 0xA0;
                p->clut = 0x3A7F;
                p->w = 0x20;
                p->h = 0x20;
                addp1(ot, p);
                p++;
            }

            x -= step;
        }
    }

    ((Mode *)p)->len = 1;
    ((Mode *)p)->code = 0xE100020F;
    addp0(ot, p);
    p = (Sprt *)((Mode *)p + 1);
    D_800EC414_gamePrim = p;
}
