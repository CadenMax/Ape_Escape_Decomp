#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

extern void func_8013F4F4(void);
extern void func_80055348(void);

void func_80054BEC(void) {
    if (D_800EC410.level == 0x14) {
        func_8013F4F4();
    } else {
        func_80055348();
    }
}
