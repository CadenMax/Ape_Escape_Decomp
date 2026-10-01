#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

void StageClock_AddSeconds_8005DD74(s16 seconds) {
    D_800EC410_game.stageClock += seconds * 0x3C;
}
