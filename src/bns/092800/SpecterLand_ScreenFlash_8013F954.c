#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

extern Game D_800EC410_game;

void SpecterLand_ScreenFlash_8013F954(u32 color) {
    u32 *p;
    u32 *ot;

    p = D_800EC410_game.prim;
    ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    ((P_TAG *)p)->len = 3;
    p[1] = color | 0x62000000;
    p[3] = 0x01000180;
    p[2] = 0;
    ((P_TAG *)p)->addr = ((P_TAG *)ot)->addr;
    ((P_TAG *)ot)->addr = (u32)p;

    p += 4;
    ((P_TAG *)p)->len = 1;
    p[1] = 0xE1000220;
    ((P_TAG *)p)->addr = ((P_TAG *)ot)->addr;
    ((P_TAG *)ot)->addr = (u32)p;

    D_800EC410_game.prim = p + 2;
}
