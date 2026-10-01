#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void func_8013F71C(void);

void ZakoAI_Type50_80054F40(void) {
    if (D_800EC410_game.level == 4) {
        func_8013F71C();
    }
}
