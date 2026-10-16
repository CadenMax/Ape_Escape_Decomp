#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013DF54(void);
extern void func_80140880(void);
extern void func_8014116C(void);
extern void func_8013F504(void);

void ZakoAI_Type28_800546FC(void) {
    switch (D_800EC410_game.level) {
    case 2:
        func_8013DF54();
        break;
    case 3:
        func_80140880();
        break;
    case 10:
        func_8014116C();
        break;
    case 9:
        func_8013F504();
        break;
    }
}
