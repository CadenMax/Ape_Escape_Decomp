#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} PTag;

typedef union {
    u32 val;
    struct {
        u8 r, g, b, cd;
    } c;
} RGBC;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
    RGBC col;
    s16 x0, y0;
    s16 x1, y1;
} LineF2;

extern Game D_800EC410_game;
extern LineF2 *D_800EC414_gamePrim;
extern u32 D_800BF750_smallocOwners[];

void Mem_DebugDrawBlocks_8008C2F4(void) {
    CVECTOR col;
    LineF2 *p;
    PTag *ot;
    s32 i;
    s16 top;
    s16 bottom;
    u8 len;
    u8 code;

    i = 0;
    top = 10;
    bottom = 0x1A;
    len = 3;
    code = 0x40;
    ot = (PTag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    p = D_800EC410_game.prim;

    for (; i < 0x40; i++) {
        if (D_800BF750_smallocOwners[i] == 0) {
            col.r = 0;
            col.g = 0;
            col.b = 0;
        } else {
            col.r = ((D_800BF750_smallocOwners[i] & 0x800) >> 4) + 0x40;
            col.g = ((D_800BF750_smallocOwners[i] & 0x1000) >> 5) + 0x40;
            col.b = ((D_800BF750_smallocOwners[i] & 0x2000) >> 6) + 0x40;
        }

        p->x0 = p->x1 = i + 0x118;
        p->y0 = top;
        p->y1 = bottom;
        p->col.val = *(u32 *)&col;
        p->len = len;
        p->col.c.cd = code;
        p->addr = ot->addr;
        ot->addr = (u32)p;
        p++;
    }

    D_800EC414_gamePrim = p;
}
