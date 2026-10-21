#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern MonParams *D_800B4DB0_monParams;
extern MonkeyActionInfo D_800AEA20_monkeyActionInfo[];

s32 Monkey_AnimId_80032EA4(void) {
    Monkey *p;

    p = D_800B4DC8_curMonkey;
    if (((p->action == 3) || (p->action == 8)) && (D_800B4DB0_monParams[p->id].speed2 == 0)) {
        return 0;
    }

    p = D_800B4DC8_curMonkey;
    if ((p->action >= 0x32) && (p->action <= 0x34)) {
        return p->nodeAnim;
    }

    return D_800AEA20_monkeyActionInfo[p->action].anim;
}
