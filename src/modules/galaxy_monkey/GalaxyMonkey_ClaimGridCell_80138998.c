#include "ctx.h"

extern u8 D_8013FBD8_enemyGrid[8][8];

s32 GalaxyMonkey_ClaimGridCell_80138998(s32 posX, s32 posY) {
    s32 x;
    s32 y;

    x = (posX + 0x600) / 328;
    y = (posY + 0x400) / 328;
    if (((u32)x >= 8U) || ((u32)y >= 8U)) {
        return -1;
    }

    if (D_8013FBD8_enemyGrid[x][y] != 0) {
        return 0;
    }

    D_8013FBD8_enemyGrid[x][y] = 1;
    return 1;
}
