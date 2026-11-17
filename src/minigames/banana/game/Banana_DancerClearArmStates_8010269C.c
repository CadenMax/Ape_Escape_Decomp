#include "ctx.h"
#include "banana.h"

// arm input block, layout as in Banana_DancerArmInput_80103064
void Banana_DancerClearArmStates_8010269C(BananaDancer *p) {
    s32 i;

    for (i = 0; i < 2; i++) {
        p->input[i].prev = 0;
        p->input[i].state = BANANA_ARM_INPUT_IDLE;
    }
}
