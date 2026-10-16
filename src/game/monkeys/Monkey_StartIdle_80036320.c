#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern MonParams *D_800B4DB0_monParams;

extern s32 Monkey_SetAction_80033240(s32 a);
extern u16 Monkey_Rand_80032E50(void);

void Monkey_StartIdle_80036320(void) {
    Monkey *p;
    u16 val;
    s32 len;

    Monkey_SetAction_80033240(1);
    val = Monkey_Rand_80032E50();
    p = D_800B4DC8_curMonkey;
    len = D_800B4DB0_monParams[p->id].idleTime;
    p->flags.w &= 0xFFF7FFFF;
    p->idleWait = (len * 2) - ((val * 2) % len);
}
