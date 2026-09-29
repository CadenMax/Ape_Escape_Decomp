#include "ctx.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y, w, h;
} Tile;

typedef struct {
    u8 tag[3], len;
    u32 code;
} Mode;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    u8 *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

extern Gfx D_800EC410;
extern u8 D_80139200[];
extern s16 D_801391BA;
extern s32 Save_LevelStatus_80096660(s32);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

s32 func_80137D40(void) {
    Sprt *t;

    t = (Sprt *)D_800EC410.prim;
    if (Save_LevelStatus_80096660(D_80139200[D_801391BA]) < 2) {
        return 0;
    }
    if (D_800EC410.flags % 40 > 20) {
        return 0;
    }
    {
        t->len = 4;
        t->code = 0x65;
        t->clut = 0x3F9C;
        t->x = 0x32;
        t->y = 0x10;
        t->w = 0x30;
        t->h = 0x30;
        t->u = 0;
        t->v = 0;
        addp(D_800EC410.buf[D_800EC410.index].ot, t);
        t++;
        t->len = 4;
        t->code = 0x65;
        t->clut = 0x3F9C;
        t->x = 0x11E;
        t->y = 0x10;
        t->w = 0x30;
        t->h = 0x30;
        t->u = 0;
        t->v = 0;
        addp(D_800EC410.buf[D_800EC410.index].ot, t);
        t++;
        ((Mode *)t)->len = 1;
        ((Mode *)t)->code = 0xE1000207;
        addp(D_800EC410.buf[D_800EC410.index].ot, t);
        t = (Sprt *)((u8 *)t + 8);
        D_800EC410.prim = (u8 *)t;
    }
    return 0;
}
