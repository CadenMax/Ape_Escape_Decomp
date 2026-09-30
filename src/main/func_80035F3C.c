#include "ctx.h"

// // Starts action 0x24 (edge flag 0x10), spawning func_80039268's effect unless already in 0xC/0x24.
void func_80035F3C(void) {
    if (func_80033C20() == 0) {
        func_80039268();
    }
    Monkey_SetAction_80033240(0x24);
}
