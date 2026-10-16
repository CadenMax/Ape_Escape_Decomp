#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013F408(void);
extern void func_80140984(void);
extern void func_80141760(void);
extern void func_801405CC(void);
extern void func_8013E150(void);
extern void func_8013E074(void);
extern void func_8013E02C(void);
extern void ZakoAI_SetupOnly_80055348(void);

// The handler for zako types 0x10, 0x4B: D_800AF430_zakoHandlers[0x10], [0x4B] all point here.
void ZakoAI_Type10_4B_80054474(void) {
    switch (D_800EC410_game.stage) {
    case 5:
        func_8013F408();
        break;
    case 9:
        func_80140984();
        break;
    case 10:
        func_80141760();
        break;
    case 20:
        func_801405CC();
        break;
    case 21:
        if (D_800EC410_game.room < 0x3B) {
            func_8013E150();
        } else {
            func_8013E074();
        }
        break;
    case 29:
        func_8013E02C();
        break;
    default:
        ZakoAI_SetupOnly_80055348();
        break;
    }
}
