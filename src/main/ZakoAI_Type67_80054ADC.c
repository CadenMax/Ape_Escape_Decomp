#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013D484(void);
extern void func_8013FE8C(void);

void ZakoAI_Type67_80054ADC(void) {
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
