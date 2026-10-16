#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_801407DC(void);
extern void func_8013EEB4(void);

// The handler for zako types 0x42, 0x4C: D_800AF430_zakoHandlers[0x42], [0x4C] all point here.
void ZakoAI_Type42_4C_800550EC(void) {
    if (D_800EC410_game.stage != 0x15) {
        if (D_800EC410_game.stage == 0x16) {
            func_801407DC();
        }
    } else {
        func_8013EEB4();
    }
}
