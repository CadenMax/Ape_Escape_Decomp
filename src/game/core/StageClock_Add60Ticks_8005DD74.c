#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// adds n * 60 ticks to the stage clock
void StageClock_Add60Ticks_8005DD74(s16 n) {
    D_800EC410_game.stageClock += n * 0x3C;
}
