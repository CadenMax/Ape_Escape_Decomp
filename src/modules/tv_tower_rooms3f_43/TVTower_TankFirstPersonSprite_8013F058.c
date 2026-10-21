#include "ctx.h"
#include "game.h"

typedef struct {
    u32 tag;
    u32 code[5];
} Prim24;

extern Game D_800EC410_game;

void TVTower_TankFirstPersonSprite_8013F058(void) {
    s32 idx;
    u32 bit;
    Prim24 *p;
    OtBuf *e;

    idx = D_800EC410_game.frame & 0x1F;
    bit = D_800EC410_game.frame & 8;

    if (idx >= 0x10) {
        idx = 0x1F - idx;
    }

    idx = idx * 8 + 0x60;
    p = D_800EC410_game.prim;
    e = (OtBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ((u8 *) p)[3] = 5;
    p->code[0] = 0xE100021B;
    p->code[1] = (idx << 16) | (idx << 8) | idx | 0x66000000;
    p->code[2] = 0x7000A4;
    p->code[4] = 0x200038;
    p->code[3] = (bit << 10) | 0x7CED00A0;
    p->tag = (p->tag & 0xFF000000) | (e->ot[1] & 0x00FFFFFF);
    e->ot[1] = (e->ot[1] & 0xFF000000) | ((u32) p & 0x00FFFFFF);
    D_800EC410_game.prim = p + 1;
}
