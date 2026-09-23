#include "ctx.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 unk0;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 tpage;
} Mode;

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s32 xy;
    s16 w, h;
} Tile;

extern GfxCtx D_800EC410;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

void func_801383D4(s32 arg0, u8 *arg1) {
    u8 *p = D_800EC410.prim;
    addp((u32 *)D_800EC410.buf[D_800EC410.bufIdx].ot, p);
    ((Mode *)p)->tpage = 0xE1000000 | ((arg1[3] & 3) << 5);
    ((Mode *)p)->len = 4;
    p += 4;
    ((Tile *)p)->w = 0x180;
    ((Tile *)p)->xy = 0;
    ((Tile *)p)->h = 0x100;
    ((Tile *)p)->r = arg1[0];
    ((Tile *)p)->g = arg1[1];
    ((Tile *)p)->b = arg1[2];
    ((Tile *)p)->code = 0x63;
    p += 0x10;
    D_800EC410.prim = p;
}
