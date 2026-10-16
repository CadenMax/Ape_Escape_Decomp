#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_RestartAnim_800331D0();

void Monkey_StartDashBrake_8003614C(void) {
    Monkey *p = D_800B4DC8_curMonkey;

    if (p->action != 0x3E) {
        p->actionTime = 0;
        p->actionLen = 0x32;
        p->action = 0x3E;
        p->avoidNode = p->nodeHistory[1];
        Monkey_RestartAnim_800331D0(p, 0x3E);
    }
}
