#include "ctx.h"

// // When the current action has ended, Monkey_Decide; no callers in main.
void func_8003FCC8(void) {
    if (Monkey_ActionRunning_80033A5C() == 0) {
        Monkey_Decide_800378E0();
    }
}
