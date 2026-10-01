#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013D67C(void);
extern void func_8013E8B4(void);

void ZakoAI_Type1D_800549B8(void) {
    switch (D_800EC410_game.level) {
    case 33:
    case 8:
        func_8013D67C();
        break;
    case 9:
        func_8013E8B4();
        break;
    }
}
