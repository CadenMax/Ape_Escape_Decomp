#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_801411B8(void);
extern void func_8013EAF8(void);
extern void func_8013FF2C(void);

void ZakoAI_Type32_80055020(void) {
    switch (D_800EC410_game.level) {
    case 4:
    case 33:
        func_801411B8();
        break;
    case 9:
        func_8013EAF8();
        break;
    case 17:
        func_8013FF2C();
        break;
    }
}
