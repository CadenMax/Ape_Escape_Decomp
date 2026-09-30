#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_801407DC(void);
extern void func_8013EEB4(void);

void ZakoAI_Type42_800550EC(void) {
    if (D_800EC410_game.level != 0x15) {
        if (D_800EC410_game.level == 0x16) {
            func_801407DC();
        }
    } else {
        func_8013EEB4();
    }
}
