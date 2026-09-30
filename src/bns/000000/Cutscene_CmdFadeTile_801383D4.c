#include "ctx.h"
#include "tag24.h"
#include "game.h"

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

extern Game D_800EC410_game;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

void Cutscene_CmdFadeTile_801383D4(s32 arg0, u8 *arg1) {
    u8 *p = D_800EC410_game.prim;
    addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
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
    D_800EC410_game.prim = p;
}
