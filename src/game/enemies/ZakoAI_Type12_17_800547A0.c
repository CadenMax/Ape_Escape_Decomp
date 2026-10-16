#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013FCE0(void);
extern void func_80141CFC(void);
extern void ZakoAI_SetupOnly_80055348(void);

// The handler for zako types 0x12, 0x17: D_800AF430_zakoHandlers[0x12], [0x17] all point here.
void ZakoAI_Type12_17_800547A0(void) {
    switch (D_800EC410_game.level) {
    case 12:
        func_8013FCE0();
        break;
    case 22:
        func_80141CFC();
        break;
    default:
        ZakoAI_SetupOnly_80055348();
        break;
    }
}
