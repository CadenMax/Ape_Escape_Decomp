#include "ctx.h"

// Starts swim action 0x24 (edge flag 0x10, turnSteps <= 0), with the splash (Monkey_Splash_80039268) unless already swimming.
void Monkey_StartSwim_80035F3C(void) {
    if (Monkey_IsSwimming_80033C20() == 0) {
        Monkey_Splash_80039268();
    }

    Monkey_SetAction_80033240(0x24);
}
