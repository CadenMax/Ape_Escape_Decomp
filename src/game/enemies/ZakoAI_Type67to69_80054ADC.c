#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013D484(void);
extern void func_8013FE8C(void);

// The handler for zako types 0x67, 0x68, 0x69: D_800AF430_zakoHandlers[0x67], [0x68], [0x69] all point here. Runtime: slots of types 0x67 and 0x68 both ran it in room 0x0D (exp-v-m3-types-room0D).
void ZakoAI_Type67to69_80054ADC(void) {
    switch (D_800EC410_game.level) {
    case 5:
        func_8013D484();
        break;
    case 20:
    case 33:
        func_8013FE8C();
        break;
    }
}
