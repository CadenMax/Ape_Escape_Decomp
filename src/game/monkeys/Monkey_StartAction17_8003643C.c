#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern void Monkey_RestartAnim_800331D0(s32);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

// Starts action 0x17 and queues voice 0x46 after 30 frames (Monkey_DecideCalm's last branch, 9% of the time there).
void Monkey_StartAction17_8003643C(void) {
    Monkey *p = D_800B4DC8_curMonkey;

    if (p->action != 0x17) {
        p->action = 0x17;
        Monkey_RestartAnim_800331D0(0x17);
    }

    Monkey_QueueVoice_80033764(0x46, 0x1E);
}
