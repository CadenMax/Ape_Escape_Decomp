#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 code;
    u32 xy;
    u32 wh;
} Prim;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

extern Game D_800EC410_game;

void Screen_Darken_800469B0(s32 shade) {
    Prim *p;
    DrawBuf *b;

    p = D_800EC410_game.prim;
    b = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    p->len = 3;
    p->code = (shade << 16 | shade << 8 | shade) | 0x62000000;
    p->xy = 0;
    p->wh = 0x01000180;
    p->addr = b->ot[0].addr;
    b->ot[0].addr = (u32)p;
    p++;
    p->len = 1;
    p->code = 0xE1000240;
    p->addr = b->ot[0].addr;
    b->ot[0].addr = (u32)p;
    D_800EC410_game.prim = (Prim *)((u8 *)p + 8);
}
