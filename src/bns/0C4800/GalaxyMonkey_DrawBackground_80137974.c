#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3];
    u8 len;
    u32 tpage;
    u8 r, g, b, code;
    s16 x, y;
    u16 uv;
    u16 clut;
    u32 wh;
} TSprt;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 rgbc;
    u32 xy;
} Tile1;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 rgbc;
    s16 x, y, w, h;
} Tile;

typedef struct {
    u32 ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    s16 x;
    s16 y;
    s16 vy;
    s16 pad;
    u32 color;
} Star;

typedef struct {
    u8 pad0[0x1D];
    u8 unk1D;
    u8 pad1E[0x55 - 0x1E];
    u8 unk55;
} PadStruct;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern Star *D_8013FCB8_stars;
extern s32 D_8013F020_bgScroll;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern PadStruct D_8013FC38_players;
extern s32 Math_StepToward_800463C4(s32, s32, s32);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

#define TPS(tp, px, py, puv, pclut, pwh)                       \
    ((TSprt *)p)->len = 5;                                     \
    ((TSprt *)p)->tpage = tp;                                  \
    ((TSprt *)p)->code = 0x65;                                 \
    ((TSprt *)p)->x = px;                                      \
    ((TSprt *)p)->y = py;                                      \
    ((TSprt *)p)->wh = pwh;                                    \
    ((TSprt *)p)->uv = puv;                                    \
    ((TSprt *)p)->clut = pclut;                                \
    addp(&buf->ot[0xFFF], p);                                  \
    p += sizeof(TSprt);

void GalaxyMonkey_DrawBackground_80137974(void) {
    u8 *p;
    Star *s;
    s32 sc;
    DrawBuf *buf;
    s32 x;
    s32 y;
    s32 z;
    s32 w1, w2, w3, w4, w5, w6;
    s32 i;

    p = D_800EC410_game.prim;
    s = D_8013FCB8_stars;
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    sc = D_8013F020_bgScroll;
    x = sc >> 4;
    if (x > -0x100 && x < 0x100) {
        y = x + 0x80;
        TPS(0xE10002AB, 0, y, 0, 0x3FA0, 0x800100);
        TPS(0xE10002AD, 0x100, y, 0, 0x3FA0, 0x800080);
    }
    if (x - 0x200 > 0) {
        y = x - 0x280;
        if (y > 0) {
            y = 0;
        }
        TPS(0xE10002A8, 0, y, 0, 0x3FE0, 0x800100);
        TPS(0xE10002AA, 0x100, y, 0, 0x3FE0, 0x800080);
    }
    z = sc >> 3;
    w1 = z - 0x40;
    if (z > 0 && z < 0x180) {
        TPS(0xE1000229, 0x100, w1, 0x8040, 0x36B7, 0x400040);
    }
    w2 = z - 0x130;
    if (z > 0xF0 && z < 0x270) {
        TPS(0xE1000229, 0x20, w2, 0x8000, 0x3677, 0x400040);
    }
    w3 = z - 0x220;
    if (z > 0x1D0 && z < 0x370) {
        TPS(0xE100022A, 0x100, w3, 0x8000, 0x3737, 0x500050);
    }
    w4 = z - 0x2C0;
    if (z > 0x280 && z < 0x400) {
        TPS(0xE1000228, 0xC4, w4, 0x8060, 0x3777, 0x400040);
    }
    w5 = z - 0x360;
    if (z > 0x320 && z < 0x4A0) {
        TPS(0xE1000228, 0x20, w5, 0x80A0, 0x37B7, 0x400050);
    }
    w6 = z - 0x420;
    if (z > 0x3C0 && z < 0x580) {
        TPS(0xE1000228, 0x100, w6, 0x8000, 0x37F7, 0x600060);
    }
    for (i = 0; i < 0x40; i++, s++) {
        ((Tile1 *)p)->rgbc = ((u16)(D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) << 8) |
                             ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) | 0x808080;
        ((Tile1 *)p)->len = 2;
        ((u8 *)p)[7] = 0x68;
        ((Tile1 *)p)->xy = *(u32 *)&s->x;
        addp(&buf->ot[0xFFF], p);
        p += sizeof(Tile1);
        s->y += s->vy;
        if (s->y > 0x100) {
            s->x = (D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) & 0x1FF;
            s->y = 0;
            s->vy = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 3) + 1;
            s->color = ((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) & 0xFF00) | 0xFF00FF;
        }
    }
    ((Tile *)p)->len = 3;
    ((Tile *)p)->rgbc = 0;
    ((u8 *)p)[7] = 0x60;
    ((Tile *)p)->w = 0x180;
    ((Tile *)p)->x = 0;
    ((Tile *)p)->y = 0;
    ((Tile *)p)->h = 0x100;
    addp(&buf->ot[0xFFF], p);
    p += sizeof(Tile);
    D_800EC414_gamePrim = p;
    if (D_8013FC38_players.unk1D + D_8013FC38_players.unk55 > 0) {
        sc++;
    } else {
        sc = Math_StepToward_800463C4(sc, 0, 8);
    }
    if (sc > 0x3840) {
        sc = 0x3840;
    }
    D_8013F020_bgScroll = sc;
}
