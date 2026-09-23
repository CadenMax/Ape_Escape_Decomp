#include "ctx.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    u32 xy;
    u32 wh;
} Tile;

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

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void func_8009BAA8(s32 a, s32 b, s32 c) {
    u8 *p;
    u32 *ot;
    u32 col;

    p = D_800EC410.prim;
    col = (c << 16) | (c << 8) | c;
    ot = D_800EC410.ot;

    *(u32 *)&((Tile *)p)->r = col;
    ((Tile *)p)->len = 3;
    ((Tile *)p)->code = 0x62;
    ((Tile *)p)->xy = 0;
    ((Tile *)p)->wh = (a << 16) | 0x180;
    addp(ot, p);
    p += 16;
    *(u32 *)&((Tile *)p)->r = col;
    ((Tile *)p)->len = 3;
    ((Tile *)p)->code = 0x62;
    ((Tile *)p)->xy = (0x100 - b) << 16;
    ((Tile *)p)->wh = (b << 16) | 0x180;
    addp(ot, p);
    p += 16;
    ((Mode *)p)->len = 1;
    ((Mode *)p)->mode = 0xE1000240;
    addp(ot, p);
    p += 8;
    D_800EC410.prim = p;
}
