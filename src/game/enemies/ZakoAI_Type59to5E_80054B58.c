#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013EFBC(void);
extern void func_8013E340(void);
extern void ZakoAI_Type59_Update_8013D770(void);

// The handler for zako types 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E: D_800AF430_zakoHandlers[0x59], [0x5A], [0x5B], [0x5C], [0x5D], [0x5E] all point here. Runtime: slots of types 0x59 and 0x5C both ran it in room 0x13 (exp-v-m3-types-room13).
void ZakoAI_Type59to5E_80054B58(void) {
    switch (D_800EC410_game.stage) {
    case 13:
        func_8013EFBC();
        break;
    case 29:
        func_8013E340();
        break;
    case 7:
    case 14:
        ZakoAI_Type59_Update_8013D770();
        break;
    }
}
