#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013F2E0(void);
extern void func_8013F460(void);
extern void func_80140348(void);
extern void ZakoAI_SetupOnly_80055348(void);

void ZakoAI_Type13_8005456C(void) {
    switch (D_800EC410_game.stage) {
    case 11:
        func_8013F2E0();
        break;
    case 12:
        func_8013F460();
        break;
    case 13:
        func_80140348();
        break;
    default:
        ZakoAI_SetupOnly_80055348();
        break;
    }
}
