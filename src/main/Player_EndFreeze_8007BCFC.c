#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// // Clears Game.unk815A, the 0xB freeze Player_SetMode(0xB) sets; func_80071A58 calls it when the hint-object playback (func_80071814) ends.
void Player_EndFreeze_8007BCFC(void) {
    D_800EC410_game.unk815A = 0;
}
