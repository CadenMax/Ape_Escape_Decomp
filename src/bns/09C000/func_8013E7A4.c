#include "ctx.h"
#include "game.h"

extern Game D_800EC410;
extern void func_8013E52C(void);
extern void func_8013E214(void);

void func_8013E7A4(void) {
    if (D_800EC410.room == 0x4C) {
        func_8013E52C();
    } else {
        func_8013E214();
    }
}
