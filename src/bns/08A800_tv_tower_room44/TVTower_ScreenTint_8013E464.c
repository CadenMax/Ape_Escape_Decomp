#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} P_TAG;

typedef struct {
    P_TAG tag;
    u32 code;
    u32 xy;
    u32 wh;
} MY_TILE;

typedef struct {
    P_TAG tag;
    u32 code;
} MY_DR_MODE;

extern Game D_800EC410_game;

void TVTower_ScreenTint_8013E464(u32 color) {
    u8 *p;
    u32 *ot;

    p = D_800EC410_game.prim;
    ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ((MY_TILE *)p)->tag.len = 3;
    ((MY_TILE *)p)->code = color | 0x62000000;
    ((MY_TILE *)p)->wh = 0x01000180;
    ((MY_TILE *)p)->xy = 0;
    ((P_TAG *)p)->addr = ((P_TAG *)ot)->addr;
    ((P_TAG *)ot)->addr = (u32)p;
    p += sizeof(MY_TILE);
    ((MY_DR_MODE *)p)->tag.len = 1;
    ((MY_DR_MODE *)p)->code = 0xE1000220;
    ((P_TAG *)p)->addr = ((P_TAG *)ot)->addr;
    ((P_TAG *)ot)->addr = (u32)p;
    p += sizeof(MY_DR_MODE);
    D_800EC410_game.prim = p;
}
