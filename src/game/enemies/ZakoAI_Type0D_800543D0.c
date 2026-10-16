#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013D2BC(void);
extern void func_8013D630(void);
extern void func_801424D4(void);
extern void func_8013D7AC(void);
extern void ZakoAI_SetupOnly_80055348(void);

void ZakoAI_Type0D_800543D0(void) {
    switch (D_800EC410_game.stage) {
    case 6:
    case 33:
        func_8013D2BC();
        break;
    case 27:
        func_8013D630();
        break;
    case 17:
        func_801424D4();
        break;
    case 16:
        func_8013D7AC();
        break;
    default:
        ZakoAI_SetupOnly_80055348();
        break;
    }
}