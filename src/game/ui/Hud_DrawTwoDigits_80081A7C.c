#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Digit;

extern Game D_800EC410_game;

Digit *Hud_DrawTwoDigits_80081A7C(s32 x, s32 y, s32 n, Digit *p) {
    u32 *ot = (u32 *)((u8 *)&((OtBuf *)D_800EC410_game.db[0].ot)[D_800EC410_game.bufIdx] + 0x4000);
    s32 q;

    if (n == -1) {
        p->len = 5;
        p->code = 0x65;
        p->u = 0x10;
        p->v = 0x96;
        p->mode = 0xE100021A;
        p->x = x;
        p->y = y;
        p->clut = 0x756B;
        *(u32 *)&p->w = 0xB0010;
        addPrim24(ot, p);
        return p + 1;
    }

    q = n / 10;
    p->len = 5;
    p->mode = 0xE100021A;
    p->code = 0x65;
    p->x = x;
    p->y = y;
    p->u = (q % 4) * 8;
    p->v = (q / 4) * 11 - 0x80;
    p->clut = 0x756B;
    *(u32 *)&p->w = 0xB0008;
    addPrim24(ot, p);
    p++;
    p->len = 5;
    p->mode = 0xE100021A;
    p->code = 0x65;
    p->x = x + 8;
    p->y = y;
    p->u = ((n % 10) % 4) * 8;
    p->v = ((n % 10) / 4) * 11 - 0x80;
    p->clut = 0x756B;
    *(u32 *)&p->w = 0xB0008;
    addPrim24(ot, p);
    return p + 1;
}
