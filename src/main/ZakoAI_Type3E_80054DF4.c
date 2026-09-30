#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_801407F8(void);
extern void func_8013DA5C(void);

void ZakoAI_Type3E_80054DF4(void) {
    switch (D_800EC410_game.level) {
    case 4:
        func_801407F8();
        break;
    case 0x14:
        func_8013DA5C();
        break;
    }
}
