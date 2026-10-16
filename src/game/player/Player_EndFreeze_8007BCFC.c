#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// Clears Game.inputLock, the 0xB lock Player_SetMode sets for modes 0xB and 0xE; MessageObj_DrawAll_80071A58 calls it when the hint-object playback (MessageObj_Activate_80071814) ends.
void Player_EndFreeze_8007BCFC(void) {
    D_800EC410_game.inputLock = 0;
}
