#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// True unless the exit reason (D_800EC410_game+0x8134) is 7 (quit) or 0x1C (retry);
// Player_Update only reports a monkey capture when this holds.
s32 Game_NoQuitPending_8005DD14(void) {
    u8 x = D_800EC410_game.transitionReq.b;

    if ((x != 7) && (x != 0x1C)) {
        return 1;
    }
    return 0;
}
