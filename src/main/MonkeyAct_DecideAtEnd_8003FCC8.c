#include "ctx.h"

// // Unreferenced action handler (sits between MonkeyAct_DashBrake and MonkeyAct_Fall): Monkey_Decide once the action has ended.
void MonkeyAct_DecideAtEnd_8003FCC8(void) {
    if (Monkey_ActionRunning_80033A5C() == 0) {
        Monkey_Decide_800378E0();
    }
}
