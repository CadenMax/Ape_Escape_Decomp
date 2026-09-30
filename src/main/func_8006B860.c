#include "ctx.h"

// // Per-frame: func_8006B1C8, then when Game_PlayerInControl_8005DCA8() is set func_8006BA8C (water splashes), func_8006C394 (hit-flash particles) and func_8006EFE8. Called by func_8006AA58.
void func_8006B860(void) {
    func_8006B1C8();
    if (Game_PlayerInControl_8005DCA8() != 0) {
        func_8006BA8C();
        func_8006C394();
        func_8006EFE8();
    }
}
