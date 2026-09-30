#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410;
extern void func_8013D9A8(Zako *);

void func_8013DAC8(Zako *arg0, u8 arg1, void *arg2) {
    if (((D_800EC410.frame % 5) == 0) || ((D_800EC410.frame % 17) == 0)) {
        func_8013D9A8(arg0);
    }
}
