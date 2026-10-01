#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

s32 Monkeys_ClearSavedStates_8003319C(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        D_800EC410_game.savedMonkeyStates[i] = 0;
    }
}
