#include "ctx.h"
#include "game.h"

typedef struct Item {
    s16 x;
    s16 y;
    u8 data[0x20];
} Item;

extern Item D_801404A0_messages[];
extern Game D_800EC410_game;
extern void CardMenu_DrawText_80136000(u8 *, s32, s32, s32);

s32 CardMenu_DrawChecking_8013FF2C(s32 fileScreen) {
    s32 base;
    s32 i;
    Item *e;

    base = 0x2A;

    if (fileScreen == 1) {
        base = 0;
    }

    for (i = 0; i < 3; i++) {
        if (D_801404A0_messages[base + i].x != -2 || D_800EC410_game.frame % 20 < 11) {
            CardMenu_DrawText_80136000(D_801404A0_messages[base + i].data, D_801404A0_messages[base + i].x, D_801404A0_messages[base + i].y, 0);
        }
    }

    return 0;
}
