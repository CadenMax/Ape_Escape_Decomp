#include "ctx.h"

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

typedef struct {
    u32 flags;
    u8 *prim;
    u32 *ot;
} Gfx;

extern Gfx D_800EC410;

u8 *func_800821B0(s32 x, s32 y, s32 width) {
    u8 *p = D_800EC410.prim;
    u32 *ot = D_800EC410.ot;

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
    return D_800EC410.prim = p;
}
