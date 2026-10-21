#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// True unless the exit reason (D_800EC410_game+0x8134) is 7 (leave to the level select, e.g. pause QUIT) or 0x1C (pause Retry);
// Player_Update starts the capture transition (0x10, or 0x21 in room 0x57) and Monkey_Think_800412D0 marks a
// hitKind-8 monkey caught only when this holds.
s32 Game_NoQuitPending_8005DD14(void) {
    u8 x = D_800EC410_game.transitionReq.b;

    if ((x != 7) && (x != 0x1C)) {
        return 1;
    }

    return 0;
}
