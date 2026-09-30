#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013E38C(void);
extern void func_8013EF7C(void);

void ZakoAI_Type44_80054E54(void) {
    switch (D_800EC410_game.level) {
    case 11:
        func_8013E38C();
        break;
    case 12:
        func_8013EF7C();
        break;
    }
}
