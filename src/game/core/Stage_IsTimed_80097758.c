#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// True in timed stages: game mode 0x13 (time attack) or stage kind
// D_800EC410_game+0x812A == 3 (Buzz Attack race; seen in PCSX-Redux, where the race
// exited to results mode 0x19 and showed its clock). Callers include pause Retry,
// the HUD clock, best-time saving and the results-mode choice in Game_InGame.
s32 Stage_IsTimed_80097758(void) {
    if ((D_800EC410_game.gameMode == 0x13) || (D_800EC410_game.stageKind == 3)) {
        return 1;
    }

    return 0;
}
