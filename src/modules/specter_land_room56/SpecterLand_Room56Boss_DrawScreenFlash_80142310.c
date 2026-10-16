#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

typedef struct {
    P_TAG tag;
    u32 code;
    u32 xy;
    u32 wh;
} TILE_T;

typedef struct {
    P_TAG tag;
    u32 code;
} DR_TPAGE_T;

extern Game D_800EC410_game;

void SpecterLand_Room56Boss_DrawScreenFlash_80142310(u32 rgb) {
    TILE_T *tile;
    DR_TPAGE_T *tp;
    P_TAG *ot;
    u8 *p;

    p = D_800EC410_game.prim;
    ot = (P_TAG *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    tile = (TILE_T *)p;
    tile->tag.len = 3;
    tile->code = rgb | 0x62000000;
    tile->xy = 0;
    tile->wh = 0x01000180;
    tile->tag.addr = ot->addr;
    ot->addr = (u32)tile;
    p += sizeof(TILE_T);

    tp = (DR_TPAGE_T *)p;
    tp->tag.len = 1;
    tp->code = 0xE1000220;
    tp->tag.addr = ot->addr;
    ot->addr = (u32)tp;
    p += sizeof(DR_TPAGE_T);

    D_800EC410_game.prim = p;
}
