#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void func_8013E6BC(void);

void ZakoAI_Type27_800550AC(void) {
    if (D_800EC410_game.level == 0xA) {
        func_8013E6BC();
    }
}
