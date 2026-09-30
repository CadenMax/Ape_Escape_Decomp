#include "ctx.h"

// // Starts action 0xC (edge flag 0x10 while unk94 > 0), spawning func_80039268's effect unless already in 0xC/0x24.
void func_80035F74(void) {
    if (func_80033C20() == 0) {
        func_80039268();
    }
    Monkey_SetAction_80033240(0xC);
}
