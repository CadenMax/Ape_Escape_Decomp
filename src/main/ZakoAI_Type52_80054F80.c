#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void func_801402E8(void);

void ZakoAI_Type52_80054F80(void) {
    if ((D_800EC410_game.level == 4) || (D_800EC410_game.level == 0x21)) {
        func_801402E8();
    }
}
