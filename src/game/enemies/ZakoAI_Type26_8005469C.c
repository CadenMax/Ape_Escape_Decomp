#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013E778(void);
extern void func_8013FAEC(void);

void ZakoAI_Type26_8005469C(void) {
    switch (D_800EC410_game.level) {
    case 0xC:
        func_8013E778();
        break;
    case 0xD:
        func_8013FAEC();
        break;
    }
}
