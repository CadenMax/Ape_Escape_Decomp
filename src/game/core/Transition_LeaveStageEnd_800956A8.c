#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern s32 Game_Transition_8005D130(s32 a0, u16 a1, u16 a2);

s32 Transition_LeaveStageEnd_800956A8(void) {
    Game_Transition_8005D130(8, D_800EC410_game.room, D_800EC410_game.entrance);
    return 0;
}
