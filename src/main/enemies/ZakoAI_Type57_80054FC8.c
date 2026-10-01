#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void func_8013F740(void);
extern void func_8013E200(void);

void ZakoAI_Type57_80054FC8(void) {
    if (D_800EC410_game.level != 0xA) {
        if (D_800EC410_game.level == 0x11) {
            func_8013F740();
        }
    } else {
        func_8013E200();
    }
}
