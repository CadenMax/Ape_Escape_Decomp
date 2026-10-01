#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void func_801361D0(s32);

s32 func_80136000(void) {
    func_801361D0(0);
    D_800EC410_game.gameMode = 9;
    return 0;
}
