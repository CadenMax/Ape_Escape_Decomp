#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} P_TAG;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 mode;
    u32 code;
    u32 xy;
    u32 uv;
    u32 wh;
} CaptionPrim;

extern Game D_800EC410_game;

void Credits_DrawSonyCaption_80136624(s32 y) {
    CaptionPrim *p;
    P_TAG *ot;

    p = D_800EC410_game.prim;
    ot = (P_TAG *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    p->len = 5;
    p->mode = 0xE1000207;
    p->code = 0x65000000;
    p->xy = (y << 16) | 0x20;
    p->wh = 0x180100;
    p->uv = 0x3E9CC800;
    p->addr = ot[2].addr;
    ot[2].addr = (u32)p;
    p++;

    p->len = 5;
    p->mode = 0xE1000208;
    p->code = 0x65000000;
    p->xy = (y << 16) | 0x120;
    p->wh = 0x180040;
    p->uv = 0x3E9CC800;
    p->addr = ot[2].addr;
    ot[2].addr = (u32)p;
    p++;

    D_800EC410_game.prim = p;
}
