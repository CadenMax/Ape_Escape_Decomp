#include "ctx.h"
#include "game.h"

extern void func_8013FB20(void);
extern void func_8013D810(void);

extern Game D_800EC410;

void ZakoAI_Type47_80054810(void) {
    switch (D_800EC410.level) {
    case 0x11:
        func_8013FB20();
        break;
    case 0x1B:
        func_8013D810();
        break;
    }
}
