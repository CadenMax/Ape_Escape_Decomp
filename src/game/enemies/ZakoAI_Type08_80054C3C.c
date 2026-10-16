#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void func_80140800(void);

void ZakoAI_Type08_80054C3C(void) {
    if (D_800EC410_game.level == 0x1D) {
        func_80140800();
    }
}
