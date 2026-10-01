#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_SetAction_80033240(s32 a);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void Monkey_EndFly_80035E8C(void) {
    Monkey_SetAction_80033240(0x36);
    D_800B4DC8_curMonkey->contact = 0;
    Monkey_QueueVoice_80033764(0x47, 3);
}
