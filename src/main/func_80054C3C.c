#include "ctx.h"
#include "game.h"

extern Game D_800EC410;
extern void func_80140800(void);

void func_80054C3C(void) {
    if (D_800EC410.level == 0x1D) {
        func_80140800();
    }
}
