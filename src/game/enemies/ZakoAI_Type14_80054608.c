#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013EF54(void);
extern void func_8013F08C(void);
extern void func_8013F7E0(void);
extern void ZakoAI_SetupOnly_80055348(void);

void ZakoAI_Type14_80054608(void) {
    switch (D_800EC410_game.stage) {
    case 21:
        func_8013F7E0();
        break;
    case 5:
        func_8013EF54();
        break;
    case 15:
        func_8013F08C();
        break;
    default:
        ZakoAI_SetupOnly_80055348();
        break;
    }
}
