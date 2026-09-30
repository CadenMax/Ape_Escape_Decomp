#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

extern void func_8013FCE0(void);
extern void func_80141CFC(void);
extern void func_80055348(void);

void func_800547A0(void) {
    switch (D_800EC410.level) {
    case 12:
        func_8013FCE0();
        break;
    case 22:
        func_80141CFC();
        break;
    default:
        func_80055348();
        break;
    }
}
