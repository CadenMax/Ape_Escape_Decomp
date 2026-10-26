#include "ctx.h"
#include "game.h"
#include "zako.h"

extern void func_801412FC(void);

void ZakoAI_Type06_80055144(void) {
    if (D_800EC410_game.stage == 0x16) {
        func_801412FC();
    } else {
        // Called through a cast where the bytes need it: it passes no arguments to a function that takes 1.
        ((void (*)(void))ZakoAI_SetupOnly_80055348)();
    }
}
