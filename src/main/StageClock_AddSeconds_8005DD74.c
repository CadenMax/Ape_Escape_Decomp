#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

void StageClock_AddSeconds_8005DD74(s16 arg0) {
    D_800EC410.stageClock += arg0 * 0x3C;
}
