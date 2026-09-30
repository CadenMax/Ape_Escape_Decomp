#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

// D_800EC410.unk815A = 0 (clears the 0xB freeze that Player_SetMode(0xB) sets); func_80071A58 calls it when the func_80071814 playback ends.
void func_8007BCFC(void) {
    D_800EC410.unk815A = 0;
}
