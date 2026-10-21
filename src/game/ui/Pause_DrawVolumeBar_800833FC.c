#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u32 uvclut;
} Sprite;

typedef struct {
    u8 tag[3], len;
    u32 rgb0;
    s16 x0, y0;
    u32 rgb1;
    s16 x1, y1;
    u32 rgb2;
    s16 x2, y2;
    u32 rgb3;
    s16 x3, y3;
} PolyG4;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern u32 D_800B291C_volumeBarUVs[];

static inline void addp5(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void Pause_DrawVolumeBar_800833FC(s32 x, s32 y, s32 n) {
    u8 *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;
    s32 i;
    s32 ty;
    s32 t;
    s32 c0;
    u32 *uv = D_800B291C_volumeBarUVs;

    ((Sprite *)p)->len = 3;
    ((Sprite *)p)->code = 0x7D;
    ((Sprite *)p)->uvclut = uv[0];
    ((Sprite *)p)->x = x - 8;
    ((Sprite *)p)->y = y;
    addp5(ot, p);
    p += 16;
    ((Sprite *)p)->len = 3;
    ((Sprite *)p)->code = 0x7D;    ((Sprite *)p)->uvclut = uv[1];

    ((Sprite *)p)->x = x + 0x86;
    ((Sprite *)p)->y = y;
    addp5(ot, p);
    p += 16;
    x += 6;

    for (i = 0; i < n; i += 8) {
        t = y + 16;
        c0 = 0xFFFF - (i << 9);
        ty = (i >> 3) - 15;
        ty = y - ty;
        ((PolyG4 *)p)->rgb1 = 0xFFFF - ((i + 7) << 9);
        ((PolyG4 *)p)->rgb3 = 0xFFFF - ((i + 7) << 9);
        ((PolyG4 *)p)->x0 = x;
        ((PolyG4 *)p)->y0 = ty;
        ((PolyG4 *)p)->x2 = x;
        ((PolyG4 *)p)->y2 = t;
        ((PolyG4 *)p)->rgb0 = c0;
        ((PolyG4 *)p)->rgb2 = 0xFFFF - (i << 9);
        ((PolyG4 *)p)->x1 = x + 7;
        ((PolyG4 *)p)->y1 = ty;
        ((PolyG4 *)p)->x3 = x + 7;
        ((PolyG4 *)p)->y3 = t;
        ((PolyG4 *)p)->len = 8;
        p[7] = 0x38;
        addp5(ot, p);
        p += 0x24;
        x += 8;
    }

    D_800EC414_gamePrim = p;
}
