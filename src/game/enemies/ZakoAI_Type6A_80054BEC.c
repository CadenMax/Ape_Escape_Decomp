#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013F4F4(void);
extern void ZakoAI_SetupOnly_80055348(void);

void ZakoAI_Type6A_80054BEC(void) {
    if (D_800EC410_game.level == 0x14) {
        func_8013F4F4();
    } else {
        ZakoAI_SetupOnly_80055348();
    }
}
