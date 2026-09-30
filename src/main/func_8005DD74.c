#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

void func_8005DD74(s16 arg0) {
    D_800EC410.stageClock += arg0 * 0x3C;
}
