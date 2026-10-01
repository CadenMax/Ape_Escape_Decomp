#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_RestartAnim_800331D0(s32);

void Monkey_StartDashStop_80036194(void) {
    Monkey *p = D_800B4DC8_curMonkey;

    if (p->action != 0x3F) {
        p->action = 0x3F;
        p->avoidNode = p->nodeHistory[1];
        Monkey_RestartAnim_800331D0(0x3F);
    }
}
