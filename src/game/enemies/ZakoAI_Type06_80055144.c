#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_801412FC(void);
extern void ZakoAI_SetupOnly_80055348(void);

void ZakoAI_Type06_80055144(void) {
    if (D_800EC410_game.stage == 0x16) {
        func_801412FC();
    } else {
        ZakoAI_SetupOnly_80055348();
    }
}
