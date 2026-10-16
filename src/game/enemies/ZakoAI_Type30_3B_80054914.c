#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_80140264(void);
extern void func_8013EED0(void);
extern void func_8013FF9C(void);
extern void func_8013D1BC(void);

// The handler for zako types 0x30, 0x3B: D_800AF430_zakoHandlers[0x30], [0x3B] all point here.
void ZakoAI_Type30_3B_80054914(void) {
    switch (D_800EC410_game.stage) {
    case 10:
        func_80140264();
        break;
    case 3:
        func_8013EED0();
        break;
    case 9:
        func_8013FF9C();
        break;
    case 15:
        func_8013D1BC();
        break;
    }
}
