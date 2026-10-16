#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_SetAction_80033240(s32 a);

// Action 1 with no wait and flags bit19 set: the next look turns toward the target with voice Monkey_LookVoice_80035770. Used by Monkey_Think when actions 6 and 0x40 end with the monkey not alerted, and by its node-trigger tail.
void Monkey_StartLookAtTarget_800363C4(void) {
    Monkey *m;

    m = D_800B4DC8_curMonkey;
    Monkey_SetAction_80033240(1);
    m->idleWait = 0;
    m->flags.w = m->flags.w | 0x80000;
}
