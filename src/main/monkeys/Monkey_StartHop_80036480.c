#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_RestartAnim_800331D0(s32);
extern void Monkey_Show_80036B98(void);

void Monkey_StartHop_80036480(void) {
    Monkey *p;

    p = D_800B4DC8_curMonkey;
    if (p->action != 0x2A) {
        p->action = 0x2A;
        Monkey_RestartAnim_800331D0(0x2A);
        D_800B4DC8_curMonkey->hopCount = 0;
        p = D_800B4DC8_curMonkey;
        p->hopBaseY = p->posY;
        Monkey_Show_80036B98();
    }
}
