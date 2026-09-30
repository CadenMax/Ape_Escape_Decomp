#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void func_8013EA4C(void);

void ZakoAI_Type3C_80054DB4(void) {
    if (D_800EC410_game.level == 0x11) {
        func_8013EA4C();
    }
}
