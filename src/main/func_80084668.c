#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

extern void func_80083D88(void);
extern void func_8008442C(void);

void func_80084668(void) {
    if (D_800EC410.unk8100 == 0) {
        func_80083D88();
    }
    func_8008442C();
}
