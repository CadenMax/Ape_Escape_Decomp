#include "ctx.h"
#include "game.h"
#include "tag24.h"
static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

typedef struct {
    u32 addr:24, len:8;
} Tag;

typedef struct {
    Tag ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3], len;
    u32 mode;
} DrMode;

extern Game D_800EC410_game;
extern s16 D_8013B4C8_blinkTimer;
extern s16 D_8013B4C6_blinkRow;
extern u16 D_8013B4C0_blinkX[];
extern u16 D_800AE9D0_rand1;
// Unreferenced: blinks a 56x13 sprite at one of three random rows (y 0x3C + 40*i), re-picked every 20-220 frames.
s32 Briefing_DrawBlinkSprite_80138370(void) {
    u8 *p;
    s32 k;
    s16 t;
    u16 r;

    if (D_8013B4C8_blinkTimer > 0) {
        t = D_8013B4C8_blinkTimer - 1;
        D_8013B4C8_blinkTimer = t;

        if (t % 10 >= 6) {
            return 0;
        }
    } else {
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;
        D_8013B4C6_blinkRow = (r >> 8) % 3U;
        r = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = r;
        D_8013B4C8_blinkTimer = ((u16)((r >> 8) % 11U) + 1) * 20;
    }

    k = D_8013B4C6_blinkRow + 2;
    if (k >= 3) {
        k = D_8013B4C6_blinkRow - 1;
    }

    p = D_800EC410_game.prim;
    *(u32 *)&((Sprt *)p)->r = 0x808080;
    ((Sprt *)p)->len = 4;
    ((Sprt *)p)->code = 0x64;
    ((Sprt *)p)->x = D_8013B4C0_blinkX[D_8013B4C6_blinkRow];
    ((Sprt *)p)->y = D_8013B4C6_blinkRow * 40 + 0x3C;
    ((Sprt *)p)->v = k * 13 - 0x50;
    ((Sprt *)p)->w = 0x38;
    ((Sprt *)p)->h = 0xD;
    ((Sprt *)p)->u = 0;
    ((Sprt *)p)->clut = 0x5B;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = buf->ot;
        addp(ot, p);
    }

    p += sizeof(Sprt);
    ((DrMode *)p)->len = 1;
    ((DrMode *)p)->mode = 0xE100020D;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = buf->ot;
        addp(ot, p);
    }

    D_800EC410_game.prim = p + sizeof(DrMode);
    return 0;
}
