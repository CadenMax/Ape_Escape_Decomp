#include "ctx.h"
#include "game.h"

extern void func_8013E6BC(void);

void ZakoAI_Type27_800550AC(void) {
    if (D_800EC410_game.stage == 0xA) {
        func_8013E6BC();
    }
}
