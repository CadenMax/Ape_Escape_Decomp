#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} P_TAG;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 mode;
    u32 code;
    u32 xy;
    u32 uv;
    u32 wh;
} TextPrim;

typedef struct {
    P_TAG ot[4126];
} GfxBuf;

extern Game D_800EC410_game;
extern u16 D_80137980_lineCluts[];
extern u8 D_80137880_glyphWidths[];

u8 *Credits_DrawLine_8013626C(u8 *str, s32 x, s16 ypos, s32 flags) {
    s32 y;
    TextPrim *p;
    P_TAG *ot;
    u32 semi;
    s32 fade;
    s32 v;
    u32 c;
    u32 c2;
    s32 vis, top, bot;
    s32 cr, len, inv;

    semi = 0;
    fade = 1;

    if (flags & 8) {
        semi = 0x2000000;
        fade = 0;
    }

    flags &= 3;
    cr = 0xD;
    vis = (u16)(ypos + 0x20) <= 0x140;
    y = ypos;
    top = y < 0x10;
    bot = y < 0xE0;
    inv = 0x100 - y;
    len = 5;
    {
        GfxBuf *b = (GfxBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        ot = (P_TAG *)((fade << 2) + (u32)b->ot);
    }

    p = D_800EC410_game.prim;
    // the exits are gotos: break (or a while condition) lets the loop's invariant setup move
    // above the first test; needed for the byte match
    for (;;) {
        c = *str;
        if (c == 0) {
            goto done;
        }

        if (c == cr) {
            str++;
            goto done;
        }

        if (vis) {
            v = 0x80;

            if (top) {
                v = y * 4;
                semi = 0x2000000;
            }

            if (!bot) {
                v = inv * 4;
            }

            if (fade == 0) {
                v = 0x10;
            }

            v = v < 0 ? 0 : (v > 0xFF ? 0xFF : v);
            p->mode = 0xE1000226;
            c2 = (v << 16) | (v << 8) | v | 0x64000000;
            p->code = semi | c2;
            p->xy = (y << 16) | (x & 0xFFFF);
            p->len = len;
            p->wh = 0x100010;
            p->uv = ((c >> 4) << 12) | ((c & 0xF) << 4) | (D_80137980_lineCluts[flags] << 16);
            p->addr = ot->addr;
            ot->addr = (u32)p;
            p++;
            x += D_80137880_glyphWidths[c];
        }

        str++;
    }
done:
    D_800EC410_game.prim = p;
    return str;
}
