#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u32 uvclut;
} Sprite;

typedef struct {
    u8 tag[3], len;
    u32 mode;
} Mode;

extern Game D_800EC410_game;

u8 *Pause_DrawCursor_800821B0(s32 x, s32 y, s32 width) {
    u8 *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;

    width >>= 1;
    ((Sprite *)p)->len = 3;
    ((Sprite *)p)->code = 0x7D;
    ((Sprite *)p)->x = x - width;
    ((Sprite *)p)->y = y;
    ((Sprite *)p)->uvclut = 0x7F2BC0E0;
    addPrim24(ot, p);
    p += 16;
    ((Sprite *)p)->len = 3;
    ((Sprite *)p)->code = 0x7D;
    ((Sprite *)p)->x = x + width - 16;
    ((Sprite *)p)->y = y;
    ((Sprite *)p)->uvclut = 0x7F2BC0F0;
    addPrim24(ot, p);
    p += 16;
    ((Mode *)p)->len = 1;
    ((Mode *)p)->mode = 0xE100021A;
    addPrim24(ot, p);
    p += 8;
    return D_800EC410_game.prim = p;
}
