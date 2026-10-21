#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

s32 Game_IsPlayMode_800874E4(void) {
    u16 v = D_800EC410_game.gameMode;
    if ((v == 0xD) || (v == 0xB) || (v == 0x11) || (v == 0x13) || (v == 0x18)) {
        return 1;
    }

    return 0;
}
