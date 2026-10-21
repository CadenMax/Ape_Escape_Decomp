#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_RestartAnim_800331D0();
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void Monkey_StartDash_800360F8(void) {
    Monkey *p = D_800B4DC8_curMonkey;

    p->avoidNode = p->nodeHistory[1];

    if (p->action != 0x3D) {
        p->actionTime = 0;
        p->action = 0x3D;
        Monkey_RestartAnim_800331D0();
        Monkey_QueueVoice_80033764(0x2B, 0);
    }
}
