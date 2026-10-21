#include "ctx.h"

// Starts swim action 0xC (edge flag 0x10 while turnSteps > 0), with the splash (Monkey_Splash_80039268) unless already swimming.
void Monkey_StartSwimTurning_80035F74(void) {
    if (Monkey_IsSwimming_80033C20() == 0) {
        Monkey_Splash_80039268();
    }

    Monkey_SetAction_80033240(0xC);
}
