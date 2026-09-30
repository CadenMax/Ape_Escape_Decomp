#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

extern void func_801412FC(void);
extern void func_80055348(void);

void func_80055144(void) {
    if (D_800EC410.level == 0x16) {
        func_801412FC();
    } else {
        func_80055348();
    }
}
