#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern s32 Save_ProgressByte_8009648C(s32);

// True once enough monkeys are caught: +0x816E (caught) against +0x8190 (the
// HUD's monkey count) in Time Attack, or against +0x8190 / +0x818E depending on
// +0x8136 elsewhere; levels 0x11, 0x16 and 0x18..0x1D also need a story flag
// (Save_ProgressByte_8009648C(n) == 5).
s32 Stage_CaptureGoalMet_80097B40(void) {
    Game *g = &D_800EC410_game;
    Game *h;
    u16 n;

    if (g->gameMode == 0x13) {
        return g->monkeysCaught >= g->monkeysToCatch;
    }

    switch (g->stage) {
    case 0x16:
        if (Save_ProgressByte_8009648C(0) != 5) {
            return 0;
        }

        if (g->monkeysCaught >= g->monkeysToCatch) {
            goto yes;
        }

        return 0;
    case 0x11:
        if (Save_ProgressByte_8009648C(1) != 5) {
            return 0;
        }

        if (g->monkeysCaught >= g->monkeysToCatch) {
            goto yes;
        }

        return 0;
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
        if (Save_ProgressByte_8009648C(3) != 5) {
            return 0;
        }

        if (D_800EC410_game.monkeysCaught >= D_800EC410_game.monkeysToCatch) {
        // every "goto yes" shares this one return 1 inside the switch; plain
        // return 1 statements lay the function out differently; needed for the byte match
        yes:
            return 1;
        }

        return 0;
    }

    h = &D_800EC410_game;
    n = h->clearStatus;
    if (n == 0 && h->monkeysCaught >= h->monkeysToCatch) {
        goto yes;
    }

    if (n == 1 && h->monkeysCaught >= h->stageMonkeys) {
        goto yes;
    }

    if (n == 2 && h->monkeysCaught >= h->stageMonkeys) {
        goto yes;
    }

    return 0;
}
