#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_SetAction_80033240(s32 a);

// Action 1 with no wait and flags bit19 set: the next look turns toward the target with voice Monkey_LookVoice_80035770. Used after getting up (actions 6/0x40) and by Monkey_Think's node-trigger tail.
void Monkey_StartLookAtTarget_800363C4(void) {
    Monkey *temp_s0;

    temp_s0 = D_800B4DC8_curMonkey;
    Monkey_SetAction_80033240(1);
    temp_s0->idleWait = 0;
    temp_s0->flags.w = temp_s0->flags.w | 0x80000;
}
