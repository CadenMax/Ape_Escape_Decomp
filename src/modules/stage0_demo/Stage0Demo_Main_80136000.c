#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void Stage0Demo_Run_801361D0(s32);

// Game mode 7 (bns.00C800). Unused: nothing sets mode 7. Runs Stage0Demo_Run(0), which draws "STAGE0 Demo (0)" /
// "Push Start" until Start, then goes to mode 9 (level select). Checked in PCSX-Redux.
s32 Stage0Demo_Main_80136000(void) {
    Stage0Demo_Run_801361D0(0);
    D_800EC410_game.gameMode = 9;
    return 0;
}
